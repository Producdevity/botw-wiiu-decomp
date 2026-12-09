// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyWatchKeepingWait.h"

namespace uking::ai {

bool EnemyWatchKeepingWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bcf0u, 0x1048bcf4u, 0x100f4988u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f4978u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f4968u>>(type);
}

bool EnemyWatchKeepingWait::init_(sead::Heap* heap) { return true; }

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
BOTW_EXPORT(0x02603e70, &EnemyWatchKeepingWait::leave_);
BOTW_EXPORT(0x02603e74, &EnemyWatchKeepingWait::loadParams_);

} // namespace uking::ai
