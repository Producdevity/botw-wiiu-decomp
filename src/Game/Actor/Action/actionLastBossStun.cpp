// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossStun.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool LastBossStun::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489928u, 0x10489924u, 0x1007871cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007870cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100786fcu>>(type);
}

bool LastBossStun::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void LastBossStun::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (detail::readGlobal<u32>(0x10488f34u) == 0u) {
        detail::writeGlobal<u32>(0x10488f34u, 1u);
        detail::writeGlobal<u32>(0x10488f38u, 0x1007876cu);
    }
    void* actor = detail::ptrOf(mActor);
    if (!actor || detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x10488f38u)) == 0u) {
        detail::setFailed(this);
        return;
    }

    const u16 init_ec8 = detail::readField<u16>(actor, 0xec8);
    if ((init_ec8 & 0x0400u) != 0u) {
        detail::writeField<u16>(actor, 0xec8, static_cast<u16>(init_ec8 & ~0x0400u));
        botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor), detail::globalPtr(0x10078790u), 1,
                              0);
    }

    if (botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)) == nullptr) {
        return;
    }

    mFlag1e = 0;
    mFlag1d = 0;
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x44), detail::ptrOf(mActor));

    const u32 init_ea4 = detail::readField<u32>(actor, 0xea4);
    if ((init_ea4 & 0x04u) != 0u) {
        detail::writeField<u32>(actor, 0xea4, init_ea4 & ~0x04u);
    }

    const u16 mid_ec8 = detail::readField<u16>(actor, 0xec8);
    detail::writeField<u16>(actor, 0xec8, static_cast<u16>((mid_ec8 & ~0x0001u) | 0x0010u));

    const u32 mid_ea4 = detail::readField<u32>(actor, 0xea4);
    detail::writeField<u32>(actor, 0xea4, (mid_ea4 & ~0x40000u) | 0x08u);

    const s32 state = detail::readField<s32>(actor, 0xea0);
    const f32 neg_one = detail::readGlobal<f32>(0x10078780u);
    const volatile f32 init_stun_time = static_cast<f32>(*detail::ptrOf(mStunTime_s));
    f32 stun_time = init_stun_time;
    if (state == 1) {
        mFlag1c = 1;
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100787a0u), 0, 0, 0, neg_one);
        const s32 bonus = botw::abi::call<s32>(0x024865a8u);
        stun_time = std::fmaf(static_cast<f32>(bonus),
                              static_cast<f32>(*detail::ptrOf(mAddStunTime_s)), stun_time);
        mTimer = stun_time;
        mMaxTimer = stun_time;
        mField28 = neg_one;
    } else {
        mFlag1c = 0;
        void* res = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x2bc);
        if (res != nullptr && detail::readField<u32>(res, 0x00) == 0u) {
            detail::setFinished(this);
            return;
        }
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100787b0u), 0, 0, 0, neg_one);
        const auto* ey = detail::globalPtr<sead::Vector3f>(0x10549de8u);
        mVec2c.x = ey->x;
        mVec2c.y = ey->y;
        mVec2c.z = ey->z;

        f32 base_time = static_cast<f32>(*detail::ptrOf(mShockWaveDownTime_s));
        if ((detail::readField<u16>(actor, 0xec8) & 0x0200u) != 0u) {
            base_time = static_cast<f32>(*detail::ptrOf(mStunTime_s));
        }
        mFlag1e = 1;
        const s32 bonus = botw::abi::call<s32>(0x024865a8u);
        stun_time = std::fmaf(static_cast<f32>(bonus),
                              static_cast<f32>(*detail::ptrOf(mAddStunTime_s)), base_time);
        mTimer = stun_time;
        mMaxTimer = stun_time;
        mField28 = neg_one;
    }

    u32 tail_ea4 = detail::readField<u32>(actor, 0xea4);
    if ((tail_ea4 & 0x02u) == 0u) {
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100787bcu), 0, 1, 0, neg_one);
    } else {
        tail_ea4 |= 0x0400u;
        if ((tail_ea4 & 0x04u) != 0u) {
            tail_ea4 &= ~0x04u;
        }
        detail::writeField<u32>(actor, 0xea4, tail_ea4);
        const u16 t_ec8 = detail::readField<u16>(actor, 0xec8);
        detail::writeField<u16>(actor, 0xec8, static_cast<u16>(t_ec8 & ~0x0001u));
        botw::abi::call<void>(0x02476628u, actor);
    }

    mFlag1f = 0;
    const u16 end_ec8 = detail::readField<u16>(actor, 0xec8);
    detail::writeField<u16>(actor, 0xec8, static_cast<u16>(end_ec8 & 0xfcffu));
}

void LastBossStun::loadParams_() {
    getStaticParam(&mStunTime_s, "StunTime");
    getStaticParam(&mAddStunTime_s, "AddStunTime");
    getStaticParam(&mShockWaveDownTime_s, "ShockWaveDownTime");
}

void LastBossStun::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10488f34u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                static_cast<u32>((val_3 & 0xfffffff7u)));
        botw::abi::call<void>(0x02475c98u, detail::ptrOf(mActor));
        return;
    } else {
        detail::writeGlobal<u32>(0x10488f34u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10488f38u, static_cast<u32>(0x1007876cu));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                static_cast<u32>((val_5 & 0xfffffff7u)));
        botw::abi::call<void>(0x02475c98u, detail::ptrOf(mActor));
        return;
    }
}

BOTW_EXPORT(0x022de1e8, &LastBossStun::enter_);
BOTW_EXPORT(0x022decac, &LastBossStun::leave_);
BOTW_EXPORT(0x022df110, &LastBossStun::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022de18c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022de1e0, &LastBossStun::init_);
BOTW_EXPORT(0x022ded3c, &LastBossStun::loadParams_);

} // namespace uking::action
