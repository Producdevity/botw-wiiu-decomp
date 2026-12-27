// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyWatchKeepingWait.h"

#include <cmath>

#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

bool EnemyWatchKeepingWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bcf0u, 0x1048bcf4u, 0x100f4988u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f4978u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f4968u>>(type);
}

bool EnemyWatchKeepingWait::init_(sead::Heap* heap) { return true; }

void EnemyWatchKeepingWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mIsWaiting = 0u;

    auto* actor = actor::actorView(mActor);
    botw::GuestLocal<actor::Mtx34> home_mtx;
    botw::abi::call<void>(0x037985e0u, actor, home_mtx.ptr());

    const f32 actor_fwd_x = static_cast<f32>(actor->mMtx[0][2]);
    const f32 actor_fwd_z = static_cast<f32>(actor->mMtx[2][2]);

    const s32 idle_min = static_cast<s32>(*actor::detail::ptrOf(mIdleCheckMin_s));
    const s32 idle_max = static_cast<s32>(*actor::detail::ptrOf(mIdleCheckMax_s));
#if BOTW_GUEST_LAYOUT
    const u32 rng_val = actor::globalRandom()->getU32();
#else
    const u32 rng_val = 0u;
#endif
    const s32 idle_per = static_cast<s32>(*actor::detail::ptrOf(mIdlePer_s));

    const s32 idle_frames =
        static_cast<s32>((static_cast<u64>(rng_val) * static_cast<u32>(idle_max - idle_min)) >>
                         32u) +
        idle_min;
    mIdleCheckDuration = idle_frames;
    mIdlePercent = actor::toInt(static_cast<f32>(idle_per));
    mIsIdle = 0u;
    mIdleCheckTimer = static_cast<f32>(idle_frames);

    const f32 actor_yaw = botw::abi::call<f32>(0x04210e90u, actor_fwd_x, actor_fwd_z);
    const f32 home_yaw = botw::abi::call<f32>(0x04210e90u, static_cast<f32>((*home_mtx)[0][2]),
                                              static_cast<f32>((*home_mtx)[2][2]));
    const f32 angle_diff = botw::abi::call<f32>(0x037cd910u, actor_yaw - home_yaw);

    const f32 zero = actor::detail::readGlobal<f32>(0x100f4998u);
    const f32 rot_angle = static_cast<f32>(*actor::detail::ptrOf(mRotAngle_m));
    if (rot_angle > zero) {
        const f32 wait_time = static_cast<f32>(*actor::detail::ptrOf(mWaitTime_m));
        if (wait_time > zero) {
            const s8 steps = static_cast<s8>(static_cast<u8>(actor::toInt(angle_diff / rot_angle)));
            mRotDir = (steps < 0) ? static_cast<s8>(-1) : static_cast<s8>(1);
            const s32 abs_steps = (steps < 0) ? -static_cast<s32>(steps) : static_cast<s32>(steps);
            mRotSteps = static_cast<u8>(abs_steps);
            botw::abi::call<void>(0x02603388u, this);
            return;
        }
    }

    if (std::fabs(angle_diff) < actor::detail::readGlobal<f32>(0x100f49d0u)) {
        mRotDir = static_cast<s8>(1);
        mRotSteps = 0u;
        botw::abi::call<void>(0x02603388u, this);
        return;
    }

    botw::abi::call<void>(0x02603414u, this);
}

void EnemyWatchKeepingWait::leave_() {}

void EnemyWatchKeepingWait::loadParams_() {
    getStaticParam(&mIdleCheckMin_s, "IdleCheckMin");
    getStaticParam(&mIdleCheckMax_s, "IdleCheckMax");
    getStaticParam(&mIdlePer_s, "IdlePer");
    getMapUnitParam(&mRotAngle_m, "RotAngle");
    getMapUnitParam(&mWaitTime_m, "WaitTime");
}

BOTW_EXPORT(0x0260413c, &EnemyWatchKeepingWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0260332c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02603380, &EnemyWatchKeepingWait::init_);
BOTW_EXPORT(0x02603858, &EnemyWatchKeepingWait::enter_);
BOTW_EXPORT(0x02603e70, &EnemyWatchKeepingWait::leave_);
BOTW_EXPORT(0x02603e74, &EnemyWatchKeepingWait::loadParams_);

} // namespace uking::ai
