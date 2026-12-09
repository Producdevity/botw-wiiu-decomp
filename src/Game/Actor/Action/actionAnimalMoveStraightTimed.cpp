// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalMoveStraightTimed.h"

namespace uking::action {

bool AnimalMoveStraightTimed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874a8u, 0x104874acu, 0x10017d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10017d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10017d58u>>(type);
}

bool AnimalMoveStraightTimed::init_(sead::Heap* heap) { return true; }

void AnimalMoveStraightTimed::loadParams_() {
    getStaticParam(&mFramesUntilFinish_s, "FramesUntilFinish");
    getStaticParam(&mMinUseGear_s, "MinUseGear");
    getStaticParam(&mMaxUseGear_s, "MaxUseGear");
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mMinGearAtAutoGearDown_s, "MinGearAtAutoGearDown");
    getStaticParam(&mLOSCheckTimeAhead_s, "LOSCheckTimeAhead");
    getStaticParam(&mIsFinishOnLOSCheckFail_s, "IsFinishOnLOSCheckFail");
    getStaticParam(&mUseDesiredMoveDir_s, "UseDesiredMoveDir");
    getStaticParam(&mIsAutoGearDownEnabled_s, "IsAutoGearDownEnabled");
}

BOTW_EXPORT(0x020c7c3c, &AnimalMoveStraightTimed::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020c72fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020c7350, &AnimalMoveStraightTimed::init_);
BOTW_EXPORT(0x020c79f4, &AnimalMoveStraightTimed::loadParams_);

} // namespace uking::action
