// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerZoraRide.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

void initGuestSafeString(sead::SafeString& out, u32 guest_str_addr) {
#if BOTW_GUEST_LAYOUT
    out.mStringTop = gptr<const char>::from_raw(guest_str_addr);
    out.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#else
    (void)guest_str_addr;
    out.mStringTop = "";
#endif
}

bool matchActorSubName(void* actor, u32 idx) {
    void* ss = botw::abi::call<void*>(0x02d331b4u, actor, idx);
    void* sub_str = detail::fieldPtr(actor, 0x91c);
    detail::vcallAt<void>(sub_str, 0x4, 0x1c);
    detail::vcallAt<void>(sub_str, 0x4, 0x1c);
    const char* s1 = detail::readPtr<const char>(actor, 0x91c);
    detail::vcallAt<void>(ss, 0x4, 0x1c);
    const char* s2 = detail::readPtr<const char>(ss, 0x0);
    if (s1 == s2) {
        return true;
    }
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c1 = static_cast<u8>(s1[i]);
        const u8 c2 = static_cast<u8>(s2[i]);
        if (c1 != c2) {
            return false;
        }
        if (c1 == nul) {
            return true;
        }
    }
    return false;
}

[[maybe_unused]] void ai_PlayerZoraRide_calc_02d30f5c(ksys::act::ai::Ai* self) {
    if (detail::readField<u8>(self, 0x90) == 0u) {
        void* mgr = botw::abi::call<void*>(0x0378af6cu, detail::ptrOf(self->mActor));
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x101e2670u);
        }
        if (mgr != nullptr &&
            detail::vcallAt<u32>(mgr, 0xe8, 0xc, detail::globalPtr(0x10485cdcu)) != 0u &&
            mgr != nullptr) {
            botw::abi::call<void>(0x0378dce8u, detail::fieldPtr(self, 0x20), mgr, 0u);
            detail::vcallAt<void>(detail::fieldPtr(self, 0x20), 0x14, 0x54,
                                  detail::fieldPtr(self, 0x20));

            botw::GuestLocal<std::array<be<u32>, 12>> mtx{};
            for (u32 i = 0; i < 12u; ++i) {
                (*mtx)[i] = detail::readGlobal<u32>(0x10549864u + i * 4u);
            }
            const u32 col_val = detail::readGlobal<u32>(0x101e2698u);
            (*mtx)[3] = col_val;
            (*mtx)[7] = col_val;
            (*mtx)[11] = col_val;
            botw::abi::call<void>(0x03c6fe5cu, mtx.ptr(), detail::fieldPtr(self, 0x5c));

            detail::writeField<u32>(self, 0x8c, 0u);
            detail::writeField<u16>(self, 0x3c, 0xffffu);
            detail::writeField<u16>(self, 0x3e, 0xffffu);
            detail::writeField<u32>(self, 0x38, 0x101e269cu);
            botw::abi::call<void>(0x03798804u, detail::ptrOf(self->mActor),
                                  detail::fieldPtr(self, 0x20));
            detail::writeField<u8>(self, 0x90, 1u);
        }
    }

    if (botw::abi::call<u32>(0x037b84ecu, self) != 0u) {
        return;
    }

    void* child1 = detail::vcallAt<void*>(self, 0xc, 0xd4);
    detail::vcallAt<void>(child1, 0xc, 0x34);
    void* child2 = detail::vcallAt<void*>(self, 0xc, 0xd4);
    if (detail::vcallAt<u32>(child2, 0xc, 0x2c) != 0u ||
        detail::vcallAt<u32>(child2, 0xc, 0x24) != 0u) {
        botw::GuestLocal<sead::SafeString> key;
        initGuestSafeString(*key, 0x101e26acu);
        if (botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u) {
            botw::abi::call<void>(0x02d30b00u, self, detail::globalPtr(0x101e26a4u), 0u);
            return;
        }
    }

    bool do_sub = false;
    void* actor = detail::ptrOf(self->mActor);
    if (((detail::readField<u32>(actor, 0x844) >> 8) & 1u) != 0u) {
        botw::GuestLocal<std::array<be<u32>, 2>> str18{};
        (*str18)[0] = detail::readGlobal<u32>(0x101e2638u);
        (*str18)[1] = detail::readGlobal<u32>(0x101e263cu);
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(actor, 0x394), 2u, 0u, 1u, 1u,
                                 str18.ptr(), 1u) == 0u) {
            do_sub = true;
        }
    }

    if (!do_sub) {
        if (botw::abi::call<u32>(0x02d30bc8u, self) != 0u) {
            return;
        }
    }

    bool match_5 = false;
    void* g_3798 = detail::readGlobalPtr(0x10463798u);
    if (g_3798 != nullptr) {
        if (matchActorSubName(detail::ptrOf(self->mActor), 6u)) {
            if (botw::abi::call<u32>(0x02de42bcu,
                                     detail::readPtr(detail::ptrOf(self->mActor), 0x1298),
                                     0x22u) != 0u) {
                botw::abi::call<void>(0x02a2cbf4u, g_3798);
                if (botw::abi::call<u32>(0x02a2d920u, g_3798, 2u) != 0u) {
                    botw::abi::call<void>(0x02d9b938u, detail::ptrOf(self->mActor), 5u);
                    match_5 = matchActorSubName(detail::ptrOf(self->mActor), 5u);
                    goto after_match;
                }
                botw::abi::call<void>(0x02d9e74cu, detail::ptrOf(self->mActor));
            }
            match_5 = matchActorSubName(detail::ptrOf(self->mActor), 5u);
        } else {
            match_5 = matchActorSubName(detail::ptrOf(self->mActor), 5u);
        }
    } else {
        match_5 = matchActorSubName(detail::ptrOf(self->mActor), 5u);
    }

after_match:
    if (match_5) {
        botw::GuestLocal<sead::SafeString> key;
        initGuestSafeString(*key, 0x101e26acu);
        if (botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 1u) {
            botw::abi::call<void>(0x02d30b00u, self, detail::globalPtr(0x101e26acu), 0u);
            actor = detail::ptrOf(self->mActor);
            detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x10000u);
            return;
        }
    }

    if (detail::readField<u8>(self, 0x91) != 0u) {
        detail::writeField<u8>(self, 0x91, 0u);
        return;
    }

    if (botw::abi::call<u32>(0x0378af6cu, detail::ptrOf(self->mActor)) == 0u) {
        detail::setFailed(self);
    }
}

} // namespace

void PlayerZoraRide::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x10000u);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x200u);

    actor = detail::ptrOf(mActor);
    void* sub_390 = detail::readPtr(actor, 0x390);
    const f32 blend = detail::readGlobal<f32>(0x101dde0cu);
    if (((detail::readField<u16>(sub_390, 0xd0) >> 7) & 1u) != 0u) {
        botw::abi::call<void>(0x02d4ad40u, actor, detail::globalPtr(0x101dde14u), 1u, blend);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x10>> actor_ref{};
    const u32 found =
        botw::abi::call<u32>(0x03172cc0u, detail::readGlobalPtr(0x1046ce48u), actor_ref.ptr());
    if (found != 0u) {
        void* sub_a = botw::abi::call<void*>(0x030e3a9cu, actor_ref.ptr());
        const f32 a1 = botw::abi::call<f32>(0x04210e90u, detail::readField<f32>(sub_a, 0x08),
                                            detail::readField<f32>(sub_a, 0x28));
        const f32 rad_to_deg = detail::readGlobal<f32>(0x101dde10u);
        const f32 base_deg = a1 * rad_to_deg;

        void* sub_b = botw::abi::call<void*>(0x030e3a9cu, actor_ref.ptr());
        actor = detail::ptrOf(mActor);
        const f32 dx = detail::readField<f32>(actor, 0x204) - detail::readField<f32>(sub_b, 0x0c);
        const f32 dz = detail::readField<f32>(actor, 0x224) - detail::readField<f32>(sub_b, 0x2c);
        const f32 a2 = botw::abi::call<f32>(0x04210e90u, dx, dz);
        const f32 angle_diff = a2 * rad_to_deg - base_deg;

        botw::abi::call<void>(0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394), 9u, 0u,
                              angle_diff);
    } else {
        botw::abi::call<void>(0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394), 9u, 0u,
                              detail::readGlobal<f32>(0x101dde08u));
    }

    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101dde20u), 1u,
                          blend);
    detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x9a4);
    botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
}

void PlayerZoraRide::loadParams_() {
    getStaticParam(&mLowerAngleWaitTime_s, "LowerAngleWaitTime");
    getStaticParam(&mAimAngleAddApplyAngle_s, "AimAngleAddApplyAngle");
    getStaticParam(&mAimAngleAdd_s, "AimAngleAdd");
    getStaticParam(&mAimAngleAddApplySpeed_s, "AimAngleAddApplySpeed");
}

bool PlayerZoraRide::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900dcu, 0x10491180u, 0x101dddf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ddde8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dddd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dddc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dddb8u>>(type);
}

bool PlayerZoraRide::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cfc63c, &PlayerZoraRide::enter_);
BOTW_EXPORT(0x02cfea1c, &PlayerZoraRide::isChangeable);
BOTW_EXPORT(0x02cfe3b4, &PlayerZoraRide::loadParams_);

BOTW_EXPORT(0x02cfe888, &PlayerZoraRide::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cfe9c8, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02d30f5c, &ai_PlayerZoraRide_calc_02d30f5c);

} // namespace uking::action
