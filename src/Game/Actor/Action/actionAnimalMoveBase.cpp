// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalMoveBase.h"

namespace uking::action {

void AnimalMoveBase::loadParams_() {
    getStaticParam(&mMinUseGear_s, "MinUseGear");
    getStaticParam(&mMaxUseGear_s, "MaxUseGear");
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mMinGearAtAutoGearDown_s, "MinGearAtAutoGearDown");
    getStaticParam(&mGoalDistanceTolerance_s, "GoalDistanceTolerance");
    getStaticParam(&mCanUseHorseGearInput_s, "CanUseHorseGearInput");
    getStaticParam(&mIsAutoGearDownEnabled_s, "IsAutoGearDownEnabled");
    getStaticParam(&mHasToDecelerateNearGoal_s, "HasToDecelerateNearGoal");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool AnimalMoveBase::init_(sead::Heap* heap) { return true; }

void AnimalMoveBase::leave_() {}

bool AnimalMoveBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104873c4u, 0x104873c8u, 0x10017b4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10017b3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10017b2cu>>(type);
}

BOTW_EXPORT(0x020c68f4, &AnimalMoveBase::loadParams_);

BOTW_EXPORT(0x020c5e98, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020c5eec, &AnimalMoveBase::init_);
BOTW_EXPORT(0x020c68f0, &AnimalMoveBase::leave_);
BOTW_EXPORT(0x020c7158, &AnimalMoveBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
