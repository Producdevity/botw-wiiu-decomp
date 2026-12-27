// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerIce.h"

#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct IceActorRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(IceActorRef, 0x0c);

void resolveActorLink2388(void* actor, IceActorRef* out_ref) {
    out_ref->mFlag0 = 0u;
    out_ref->mActor = nullptr;
    out_ref->mFlag8 = 0u;

    const s32 idx = detail::readField<s32>(actor, 0x238c);
    if (idx == -1) {
        botw::abi::call<void>(0x031f9dc0u, out_ref, static_cast<void*>(nullptr));
        return;
    }

    void* mgr = detail::readPtr(actor, 0x2388);
    const u8 flag = detail::readField<u8>(actor, 0x2390);
    void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
    void* obj = botw::abi::call<void*>(0x0378d8dcu, mgr, idx, static_cast<u32>(flag));
    if (obj != nullptr) {
        const auto* type =
            sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101d14f4u>::get();
        if (!detail::vcallAt<bool>(obj, 0xe8, 0x0c, type))
            obj = nullptr;
        botw::abi::call<void>(0x031f9dc0u, out_ref, obj);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);
}

void resetIceAsSlots(void* as_comp, f32 value) {
    static constexpr u32 kSlots[5][2] = {{0u, 0u}, {1u, 0u}, {0u, 1u}, {1u, 1u}, {2u, 0u}};
    for (const auto& slot : kSlots) {
        botw::GuestLocal<sead::SafeString> key{};
#if BOTW_GUEST_LAYOUT
        std::memcpy(key.ptr(), detail::globalPtr(0x101d14bcu), sizeof(sead::SafeString));
#endif
        botw::abi::call<void>(0x0370e720u, as_comp, slot[0], slot[1], key.ptr(), value);
    }
}

void applyIceImpulseY(void* actor, f32 zero_f) {
    if (void* comp = botw::abi::call<void*>(0x037966a8u, actor); comp != nullptr) {
        botw::GuestLocal<sead::Vector3f> v{};
        v->x = zero_f;
        v->y = detail::readGlobal<f32>(0x101e5f98u);
        v->z = zero_f;
        botw::abi::call<void>(0x0344ec48u, comp, v.ptr());
    }
}

} // namespace

void PlayerIce::enter_(ksys::act::ai::InlineParamPack* params) {
    void* actor = detail::ptrOf(mActor);
    const u32 res63c = detail::vcallAt<u32>(actor, 0xe8, 0x63c);
    actor = detail::ptrOf(mActor);
    const u32 bit20 = (detail::readField<u32>(actor, 0x8dc) >> 20) & 1u;
    const u8 res5e4 = detail::vcallAt<u8>(actor, 0xe8, 0x5e4);
    detail::writeField<u8>(actor, 0x12a8, res5e4);

    PlayerAction::enter_(params);

    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc,
                            detail::readField<u32>(detail::ptrOf(mActor), 0x8dc) | 0x80000000u);
    if (res63c != 0u) {
        detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc,
                                detail::readField<u32>(detail::ptrOf(mActor), 0x8dc) | 4u);
    }

    botw::GuestLocal<IceActorRef> actor_ref{};
    resolveActorLink2388(detail::ptrOf(mActor), actor_ref.ptr());
    if (detail::ptrOf(actor_ref->mActor) != nullptr &&
        botw::abi::call<u32>(0x030e0f04u, actor_ref.ptr()) == 0u) {
        botw::GuestLocal<be<u32>> msg_type{0x08000036u};
        void* transceiver = botw::abi::call<void*>(0x030e0414u, actor_ref.ptr());
        botw::abi::call<void>(0x030e9a28u, this, transceiver, msg_type.ptr(), nullptr);
    }

    if (botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor)) == 0u) {
        detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0,
                                detail::readField<u32>(detail::ptrOf(mActor), 0x8e0) | 0x100u);
        if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c) != 0u) {
            botw::abi::call<void>(0x0330556cu, detail::fieldPtr(detail::ptrOf(mActor), 0x1f74));
            if (void* comp = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
                comp != nullptr) {
                const f32 scale = detail::readGlobal<f32>(0x101d1714u);
                botw::GuestLocal<sead::Vector3f> vel{};
                vel->x = detail::readField<f32>(detail::ptrOf(mActor), 0x25c) * scale;
                vel->y = detail::readField<f32>(detail::ptrOf(mActor), 0x260) * scale;
                vel->z = detail::readField<f32>(detail::ptrOf(mActor), 0x264) * scale;
                botw::abi::call<void>(0x0344ae90u, comp, vel.ptr());
            }
            detail::writeField<u32>(detail::ptrOf(mActor), 0x850,
                                    detail::readField<u32>(detail::ptrOf(mActor), 0x850) | 8u);
            botw::abi::call<void>(0x03713120u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x42u,
                                  0x1bu, 0u, 0u);
        }
    }

    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x63c) != 0u) {
        if (void* comp = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            comp != nullptr) {
            botw::abi::call<void>(0x0344a830u, comp,
                                  detail::readField<u32>(detail::ptrOf(mActor), 0x1704));
        }
        void* sub388 = detail::readPtr(detail::ptrOf(mActor), 0x388);
        void* target = detail::vcallAt<void*>(sub388, 0x04, 0x44);
        detail::vcallAt<void>(target, 0x00, 0x54, 0u, 1u);
    }

    if (bit20 != 0u) {
        if (void* comp = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            comp != nullptr) {
            botw::GuestLocal<sead::Vector3f> pos{};
            detail::writeField<u32>(pos.ptr(), 0x0,
                                    detail::readField<u32>(detail::ptrOf(mActor), 0x1238));
            pos->y = detail::readField<f32>(detail::ptrOf(mActor), 0x123c) -
                     detail::readGlobal<f32>(0x101d1718u);
            detail::writeField<u32>(pos.ptr(), 0x8,
                                    detail::readField<u32>(detail::ptrOf(mActor), 0x1240));
            botw::abi::call<void>(0x0344b8e4u, comp, pos.ptr());
            botw::abi::call<void>(0x0344a830u, comp,
                                  detail::readField<u32>(detail::ptrOf(mActor), 0x1704));
        }
        botw::abi::call<void>(0x02d8f680u, detail::ptrOf(mActor));
    }

    bool is_blow_off = false;
    if (void* sub3fc = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
        sub3fc != nullptr) {
        if (detail::vcallAt<s32>(sub3fc, 0x1c, 0x44) == 0x16) {
            is_blow_off = true;
            botw::abi::call<void>(0x02d8f680u, detail::ptrOf(mActor));
            detail::writeField<u32>(detail::ptrOf(mActor), 0x8ec,
                                    detail::readField<u32>(detail::ptrOf(mActor), 0x8ec) &
                                        0xfffffffeu);
        }
    }

    const f32 blend_f = detail::readGlobal<f32>(0x101d1710u);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d1720u), 1u,
                          blend_f);
    botw::abi::call<void>(0x02d4b72cu, detail::ptrOf(mActor), blend_f);

    const f32 zero_f = detail::readGlobal<f32>(0x101d171cu);
    resetIceAsSlots(detail::readPtr(detail::ptrOf(mActor), 0x394), zero_f);

    if (bit20 == 0u && !is_blow_off) {
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12aa, 0u);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, zero_f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, zero_f);
    } else {
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12aa, 1u);
        f32 speed_f = 0.0f;
        f32 height_f = 0.0f;
        if (bit20 == 0u) {
            speed_f = static_cast<f32>(*mJumpSpeedFBlowOff_s);
            height_f = static_cast<f32>(*mJumpHeightBlowOff_s);
        } else {
            speed_f = static_cast<f32>(*mJumpSpeedF_s);
            height_f = static_cast<f32>(*mJumpHeight_s);
        }
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, speed_f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, speed_f);
        if (void* comp = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            comp != nullptr) {
            botw::abi::call<void>(0x0344a3e8u, comp, 1u);
            botw::abi::call<void>(0x0344e840u, comp, height_f);
        }
    }

    detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, zero_f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, zero_f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, blend_f);
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 1u);
    mCachedRate = blend_f;

    if (detail::readField<u8>(detail::ptrOf(mActor), 0x12a8) != 0u)
        applyIceImpulseY(detail::ptrOf(mActor), zero_f);

    botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor), 0u, 0u);
    botw::abi::call<void>(0x02d8e9e0u, detail::ptrOf(mActor));
    void* sub3a0 = detail::readPtr(detail::ptrOf(mActor), 0x3a0);
    detail::writeField<u32>(sub3a0, 0x10, detail::readField<u32>(sub3a0, 0x10) | 0x20000u);
    botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
}

void PlayerIce::calc_() {
    const f32 zero_f = detail::readGlobal<f32>(0x101d171cu);
    if (detail::readField<u8>(detail::ptrOf(mActor), 0x12aa) == 0u) {
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, zero_f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, zero_f);
    } else if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
        detail::vcallAt<void>(detail::fieldPtr(detail::ptrOf(mActor), 0x1e7c), 0x0c, 0x6c, 3u);
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor)) == 0u) {
        botw::abi::call<void>(0x02ddfcbcu, detail::ptrOf(mActor));
        return;
    }

    void* sub30c = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x30c);
    const f32 rate = detail::readField<f32>(sub30c, 0x164);
    if (rate != static_cast<f32>(mCachedRate)) {
        botw::abi::call<void>(0x02d53584u, detail::ptrOf(mActor), rate);
        mCachedRate = rate;
    }

    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(detail::ptrOf(mActor), 0x12fc));
    const f32 blend_f = detail::readGlobal<f32>(0x101d1710u);
    void* sub1298 = detail::readPtr(detail::ptrOf(mActor), 0x1298);
    if ((detail::readField<u32>(sub1298, 0x04) & 0x1bu) != 0u) {
        const f32 interval = static_cast<f32>(*mInputInterval_s);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, blend_f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, interval);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, interval);
    }

    const f32 stick_len =
        botw::abi::call<f32>(0x02de4170u, detail::readPtr(detail::ptrOf(mActor), 0x1298));
    if (stick_len == zero_f) {
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 1u);
    } else {
        const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
        const u32 diff = (detail::readField<u32>(detail::ptrOf(mActor), 0x169c) -
                          detail::readField<u32>(detail::ptrOf(mActor), 0x16a8)) &
                         mask;
        const s64 abs_diff = botw::abi::call<s64>(0x037cd5bcu, static_cast<s64>(diff));
        if (abs_diff > 0x08000000LL || detail::readField<u8>(detail::ptrOf(mActor), 0x12a9) != 0u) {
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 0u);
            const f32 interval = static_cast<f32>(*mInputInterval_s);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, blend_f);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, interval);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, interval);
        }
    }

    const f32 thresh = detail::readGlobal<f32>(0x101d172cu);
    const f32 val_gt = detail::readGlobal<f32>(0x101d1728u);
    if (detail::readField<f32>(detail::ptrOf(mActor), 0x12fc) > thresh) {
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ea0, static_cast<f32>(*mCountRate_s));
        resetIceAsSlots(detail::readPtr(detail::ptrOf(mActor), 0x394), val_gt);
    } else {
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ea0, val_gt);
        resetIceAsSlots(detail::readPtr(detail::ptrOf(mActor), 0x394), zero_f);
    }
    botw::abi::call<void>(0x02d90a54u, detail::ptrOf(mActor), 0u, static_cast<f32>(*mEnergyIce_s));

    if ((detail::readField<u16>(detail::ptrOf(mActor), 0x1e7c) & 0x0008u) == 0u)
        setFinished();

    const f32 y123c = detail::readField<f32>(detail::ptrOf(mActor), 0x123c);
    const f32 y1afc = detail::readField<f32>(detail::ptrOf(mActor), 0x1afc);
    if (detail::readField<u8>(detail::ptrOf(mActor), 0x12a8) == 0u) {
        const f32 limit =
            y123c + detail::readGlobal<f32>(0x101e5f9cu) + detail::readGlobal<f32>(0x101d1730u);
        if (y1afc > limit) {
            applyIceImpulseY(detail::ptrOf(mActor), zero_f);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 1u);
        }
    } else if (y1afc < y123c) {
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 0u);
    }
}

void PlayerIce::loadParams_() {
    getStaticParam(&mEnergyIce_s, "EnergyIce");
    getStaticParam(&mCountRate_s, "CountRate");
    getStaticParam(&mInputInterval_s, "InputInterval");
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpSpeedFBlowOff_s, "JumpSpeedFBlowOff");
    getStaticParam(&mJumpHeightBlowOff_s, "JumpHeightBlowOff");
}

bool PlayerIce::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff5cu, 0x10490ffcu, 0x101d1514u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d1504u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d14e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d14d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d14c4u>>(type);
}

bool PlayerIce::isChangeable() const { return false; }

BOTW_EXPORT(0x02c9e50c, &PlayerIce::enter_);
BOTW_EXPORT(0x02c9eb60, &PlayerIce::calc_);
BOTW_EXPORT(0x02c9f2a0, &PlayerIce::loadParams_);

BOTW_EXPORT(0x02c9fe0c, &PlayerIce::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c9ff4c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c9ffa0, &PlayerIce::isChangeable);

} // namespace uking::action
