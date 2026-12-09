// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionAnimalMoveGuidedBase.h"

namespace uking::action {

bool AnimalMoveGuidedBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874b0u, 0x104874bcu, 0x102a8390u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8380u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8370u>>(type);
}

bool AnimalMoveGuidedBase::init_(sead::Heap* heap) { return true; }

void AnimalMoveGuidedBase::leave_() {}

void AnimalMoveGuidedBase::loadParams_() {
    getStaticParam(&mMinUseGear_s, "MinUseGear");
    getStaticParam(&mMaxUseGear_s, "MaxUseGear");
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mAutoStopAndTurnMode_s, "AutoStopAndTurnMode");
    getStaticParam(&mMinGearAtAutoGearDown_s, "MinGearAtAutoGearDown");
    getStaticParam(&mGoalDistanceTolerance_s, "GoalDistanceTolerance");
    getStaticParam(&mCanUseHorseGearInput_s, "CanUseHorseGearInput");
    getStaticParam(&mIsAutoGearDownEnabled_s, "IsAutoGearDownEnabled");
    getStaticParam(&mHasToDecelerateNearGoal_s, "HasToDecelerateNearGoal");
    getStaticParam(&mWaitUntilPathSucceeded_s, "WaitUntilPathSucceeded");
}

BOTW_EXPORT(0x032cbe6c, &AnimalMoveGuidedBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032cbfb4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032ca8b0, &AnimalMoveGuidedBase::init_);
BOTW_EXPORT(0x032cbc00, &AnimalMoveGuidedBase::leave_);
BOTW_EXPORT(0x032cbc04, &AnimalMoveGuidedBase::loadParams_);

} // namespace uking::action
