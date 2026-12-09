// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyRandomRepeatSideStep.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool EnemyRandomRepeatSideStep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bde8u, 0x1048bde4u, 0x100efa68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100efa58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100efa48u>>(type);
}

void EnemyRandomRepeatSideStep::loadParams_() {
    getStaticParam(&mMinRepeatNum_s, "MinRepeatNum");
    getStaticParam(&mMaxRepeatNum_s, "MaxRepeatNum");
    getStaticParam(&mStepDist_s, "StepDist");
    getStaticParam(&mStepAngle_s, "StepAngle");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool EnemyRandomRepeatSideStep::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x025d7940, &EnemyRandomRepeatSideStep::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025d65cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025d7308, &EnemyRandomRepeatSideStep::loadParams_);

BOTW_EXPORT(0x025d79fc, &EnemyRandomRepeatSideStep::isChangeable);

} // namespace uking::ai
