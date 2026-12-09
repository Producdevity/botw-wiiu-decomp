// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelLineMoveAttack.h"

namespace uking::ai {

void LynelLineMoveAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mGoalRadius_s, "GoalRadius");
    getDynamicParam(&mIsSkipPrepare_d, "IsSkipPrepare");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
}

bool LynelLineMoveAttack::init_(sead::Heap* heap) { return true; }

void LynelLineMoveAttack::leave_() {}

bool LynelLineMoveAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cafcu, 0x1048cb00u, 0x10122588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10122578u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10122568u>>(type);
}

BOTW_EXPORT(0x02743d00, &LynelLineMoveAttack::loadParams_);

BOTW_EXPORT(0x02743740, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02743794, &LynelLineMoveAttack::init_);
BOTW_EXPORT(0x02743cfc, &LynelLineMoveAttack::leave_);
BOTW_EXPORT(0x027448e8, &LynelLineMoveAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
