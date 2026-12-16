// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionAnimalMoveGuidedBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool AnimalMoveGuidedBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874b0u, 0x104874bcu, 0x102a8390u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8380u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8370u>>(type);
}

bool AnimalMoveGuidedBase::init_(sead::Heap* heap) { return true; }

void AnimalMoveGuidedBase::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
    auto* nav = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424);
    if (!nav) {
        detail::setFailed(this);
        return;
    }
    s32 gear = static_cast<s32>(*detail::ptrOf(mMinUseGear_s));
    const s32 max_gear = static_cast<s32>(*detail::ptrOf(mMaxUseGear_s));
    if (max_gear >= gear) {
        const u32 rnd = botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
        const u32 range = static_cast<u32>(max_gear + 1 - gear);
        gear += static_cast<s32>((static_cast<u64>(rnd) * range) >> 32);
    }
    mSelectedGear = gear;
    const auto* s1 = detail::globalPtr<const sead::SafeString>(0x1054d670u);
    detail::vcallAt<void>(s1, 0x04, 0x1c);
    const auto* s2 = detail::globalPtr<const sead::SafeString>(0x1054d620u);
    detail::vcallAt<void>(s2, 0x04, 0x1c);
    botw::abi::call<void>(0x032cbf28u, nav, s1->cstr(), s2->cstr(), 0);
    mHasReachedGoal = 0;
}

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
BOTW_EXPORT(0x032ca8b8, &AnimalMoveGuidedBase::enter_);
BOTW_EXPORT(0x032cbc00, &AnimalMoveGuidedBase::leave_);
BOTW_EXPORT(0x032cbc04, &AnimalMoveGuidedBase::loadParams_);

} // namespace uking::action
