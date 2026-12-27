// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoonMove.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct MoonEffectNode {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mGen{};
    gptr<void> mEmitter{};
    gptr<const be<u32>> mIndexPtr{};
};
BOTW_CHECK_OFFSET(MoonEffectNode, mGen, 0x0c);
BOTW_CHECK_OFFSET(MoonEffectNode, mEmitter, 0x10);
BOTW_CHECK_OFFSET(MoonEffectNode, mIndexPtr, 0x14);

s32 toSignedIntTrunc(f64 val) {
    if (std::isnan(val))
        return static_cast<s32>(0x80000000u);
    if (val >= 2147483647.0)
        return 0x7fffffff;
    if (val <= -2147483648.0)
        return static_cast<s32>(0x80000000u);
    return static_cast<s32>(val);
}

} // namespace

void MoonMove::calc_() {
    const f32 zero_f = detail::readGlobal<f32>(0x1007c9b4u);
    auto readElem1 = []() -> void* {
        void* mgr = detail::readGlobalPtr(0x1047be88u);
        if (detail::readField<u32>(mgr, 0x45c) > 1u)
            return detail::readPtr(detail::readPtr(mgr, 0x464), 4);
        return nullptr;
    };
    auto readElem0 = []() -> void* {
        void* mgr = detail::readGlobalPtr(0x1047be88u);
        if (detail::readField<u32>(mgr, 0x45c) != 0u)
            return detail::readPtr(detail::readPtr(mgr, 0x464), 0);
        return nullptr;
    };

    const u32 u1 = detail::readField<u32>(readElem1(), 0x208c);
    const u32 u2 = detail::readField<u32>(readElem1(), 0x208c);
    const u32 u3 = detail::readField<u32>(readElem1(), 0x208c);

    const f32 moon_val = botw::abi::call<f32>(0x03661b00u, readElem0());
    f32 phase_scale = zero_f;

    botw::GuestLocal<std::array<be<u32>, 3>> rot_vec;
    (*rot_vec)[0] = detail::readGlobal<u32>(0x1007c9c8u);
    (*rot_vec)[1] = std::bit_cast<u32>(zero_f);
    (*rot_vec)[2] = std::bit_cast<u32>(zero_f);

    botw::GuestLocal<std::array<be<u32>, 3>> pos_tmp;
    botw::abi::call<void>(0x0365b3e4u, pos_tmp.ptr(), readElem1());

    botw::GuestLocal<std::array<be<u32>, 3>> pos_vec;
    (*pos_vec)[2] = (*pos_tmp)[2];
    (*pos_vec)[1] = (*pos_tmp)[1];
    (*pos_vec)[0] = (*pos_tmp)[0];

    botw::GuestLocal<std::array<be<u32>, 12>> mtx;
    botw::abi::call<void>(0x02000afcu, mtx.ptr(), rot_vec.ptr(), pos_vec.ptr());
    botw::abi::call<void>(0x03798598u, detail::ptrOf(mActor), mtx.ptr());

    void* actor = detail::ptrOf(mActor);
    const f32 min_v = detail::readGlobal<f32>(0x1007c9ccu);
    const f32 max_v = detail::readGlobal<f32>(0x1007c9d0u);
    if (moon_val < min_v || max_v < moon_val) {
        detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) & 0xfffffffeu);
    } else {
        detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) | 1u);
    }
    if (detail::readField<s32>(detail::readGlobalPtr(0x1047be88u), 0x530) == 2) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) | 1u);
    }

    void* anim = detail::readPtr(detail::ptrOf(mActor), 0x394);
    const s32 phase_i = botw::abi::call<s32>(0x0365e34cu, readElem0());
    botw::GuestLocal<std::array<be<u32>, 2>> str_pair;
    (*str_pair)[0] = detail::readGlobal<u32>(0x1007c948u);
    (*str_pair)[1] = detail::readGlobal<u32>(0x1007c94cu);
    botw::abi::call<void>(0x0370e720u, anim, 0u, 0u, str_pair.ptr(), static_cast<f32>(phase_i));

    bool scaled = false;
    f32 scale_mul = 0.0f;
    void* mgr = detail::readGlobalPtr(0x1047be88u);
    if (detail::readField<u8>(mgr, 0x651) != 0u && detail::readField<s32>(mgr, 0x530) == 1) {
        u32 extra_cond = 0u;
        if (!(moon_val < max_v)) {
            void* elem6 = detail::readField<u32>(mgr, 0x45c) > 6u
                              ? detail::readPtr(detail::readPtr(mgr, 0x464), 0x18)
                              : nullptr;
            extra_cond = botw::abi::call<u32>(0x03640becu, elem6);
        }
        void* elem0 = readElem0();
        if ((detail::readField<u8>(elem0, 0x132) != 0u &&
             moon_val < detail::readGlobal<f32>(0x1007c9e0u)) ||
            extra_cond != 0u) {
            const f32 f98 = detail::readField<f32>(readElem0(), 0x98);
            phase_scale = detail::readGlobal<f32>(0x1007c9e8u);
            const f32 base_mul = detail::readGlobal<f32>(0x1007c9e4u);
            f32 extra_mul = zero_f;
            if (f98 > max_v) {
                extra_mul = base_mul;
            } else {
                const f32 thresh_ec = detail::readGlobal<f32>(0x1007c9ecu);
                if (f98 < thresh_ec) {
                    extra_mul = (thresh_ec - f98) / thresh_ec;
                    phase_scale = std::fmaf(phase_scale, base_mul - extra_mul, phase_scale);
                } else {
                    phase_scale = zero_f;
                }
            }
            void* elem0_b = readElem0();
            if (detail::readField<u8>(elem0_b, 0x132) != 0u &&
                f98 > detail::readGlobal<f32>(0x1007c9f0u) &&
                f98 < detail::readGlobal<f32>(0x1007c9e0u)) {
                if (detail::readField<u8>(this, 0x10) == 0u) {
                    detail::writeField<u8>(this, 0x10, 1u);
                    botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor),
                                          detail::globalPtr(0x1007c9f4u), 2u,
                                          detail::fieldPtr(this, 0x14));
                    if (auto* eff =
                            reinterpret_cast<MoonEffectNode*>(detail::ptrOf(mEffectHandle1));
                        eff != nullptr &&
                        static_cast<u32>(eff->mGen) == static_cast<u32>(mEffectGen1)) {
                        detail::writeField<s32>(eff, 0x12c,
                                                toSignedIntTrunc(static_cast<f64>(phase_scale)));
                        detail::writeField<u32>(eff, 0x138,
                                                detail::readField<u32>(eff, 0x138) | 0x200000u);
                    }
                }
            } else {
                if (detail::readField<u8>(this, 0x10) != 0u) {
                    detail::writeField<u8>(this, 0x10, 0u);
                    botw::abi::call<void>(0x0383f67cu, detail::fieldPtr(this, 0x14));
                }
            }
            scaled = true;
            scale_mul = extra_mul + base_mul;
        } else {
            if (detail::readField<u8>(this, 0x10) != 0u) {
                detail::writeField<u8>(this, 0x10, 0u);
                botw::abi::call<void>(0x0383f67cu, detail::fieldPtr(this, 0x14));
            }
        }
    }

    botw::GuestLocal<std::array<be<u32>, 2>> str_pair2;
    (*str_pair2)[0] = detail::readGlobal<u32>(0x1007c948u);
    (*str_pair2)[1] = detail::readGlobal<u32>(0x1007c94cu);
    botw::abi::call<void>(0x0370e720u, detail::readPtr(detail::ptrOf(mActor), 0x394), 1u, 0u,
                          str_pair2.ptr(), phase_scale);

    void* actor_out = detail::ptrOf(mActor);
    if (scaled) {
        detail::writeField<f32>(actor_out, 0x274, std::bit_cast<f32>(u1) * scale_mul);
        detail::writeField<f32>(actor_out, 0x278, std::bit_cast<f32>(u2) * scale_mul);
        detail::writeField<f32>(actor_out, 0x27c, std::bit_cast<f32>(u3) * scale_mul);
    } else {
        detail::writeField<u32>(actor_out, 0x274, u1);
        detail::writeField<u32>(actor_out, 0x278, u2);
        detail::writeField<u32>(actor_out, 0x27c, u3);
    }
}

void MoonMove::leave_() {
    if (auto* eff = reinterpret_cast<MoonEffectNode*>(detail::ptrOf(mEffectHandle1));
        eff != nullptr && static_cast<u32>(eff->mGen) == static_cast<u32>(mEffectGen1)) {
        void* emitter = detail::ptrOf(eff->mEmitter);
        const void* fmt = detail::globalPtr(0x1007c980u);
        botw::abi::call<void>(0x03b9f470u, emitter, fmt,
                              static_cast<u32>(*detail::ptrOf(eff->mIndexPtr)));
        auto* eff2 = reinterpret_cast<MoonEffectNode*>(detail::ptrOf(mEffectHandle1));
        botw::abi::call<void>(0x03ba12a8u, emitter, eff2, fmt,
                              static_cast<u32>(*detail::ptrOf(eff2->mIndexPtr)));
        botw::abi::call<void>(0x03b95524u, detail::ptrOf(mEffectHandle1));
    }

    if (auto* eff = reinterpret_cast<MoonEffectNode*>(detail::ptrOf(mEffectHandle2));
        eff != nullptr && static_cast<u32>(eff->mGen) == static_cast<u32>(mEffectGen2)) {
        void* emitter = detail::ptrOf(eff->mEmitter);
        const void* fmt = detail::globalPtr(0x1007c998u);
        botw::abi::call<void>(0x03b9f470u, emitter, fmt,
                              static_cast<u32>(*detail::ptrOf(eff->mIndexPtr)));
        auto* eff2 = reinterpret_cast<MoonEffectNode*>(detail::ptrOf(mEffectHandle2));
        botw::abi::call<void>(0x03ba12a8u, emitter, eff2, fmt,
                              static_cast<u32>(*detail::ptrOf(eff2->mIndexPtr)));
        botw::abi::call<void>(0x03b95ad8u, detail::ptrOf(mEffectHandle2), -1);
    }
}

bool MoonMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ad4u, 0x10489ad8u, 0x1007c970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007c960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007c950u>>(type);
}

BOTW_EXPORT(0x022f79e8, &MoonMove::calc_);
BOTW_EXPORT(0x022f7fa8, &MoonMove::leave_);
BOTW_EXPORT(0x022f781c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022f819c, &MoonMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
