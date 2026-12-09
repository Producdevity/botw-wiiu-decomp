// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyRestraintCheckBattle.h"

namespace uking::ai {

bool EnemyRestraintCheckBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be00u, 0x1048bdfcu, 0x100f0938u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f0928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f0918u>>(type);
}

void EnemyRestraintCheckBattle::leave_() {}

void EnemyRestraintCheckBattle::loadParams_() {
    getStaticParam(&mCheckInterval_s, "CheckInterval");
    getStaticParam(&mCheckRandTime_s, "CheckRandTime");
    getStaticParam(&mCheckDist_s, "CheckDist");
    getStaticParam(&mCheckVmin_s, "CheckVmin");
    getStaticParam(&mCheckVmax_s, "CheckVmax");
    getStaticParam(&mCheckAngle_s, "CheckAngle");
    getStaticParam(&mIsResetInterval_s, "IsResetInterval");
}

BOTW_EXPORT(0x025e26ec, &EnemyRestraintCheckBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025e1404, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025e2068, &EnemyRestraintCheckBattle::leave_);
BOTW_EXPORT(0x025e206c, &EnemyRestraintCheckBattle::loadParams_);

} // namespace uking::ai
