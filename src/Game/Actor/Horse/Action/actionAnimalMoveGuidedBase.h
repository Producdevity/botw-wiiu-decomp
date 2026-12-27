// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimalMoveGuidedBase : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    void calc_();

  protected:
    gptr<const be<s32>> mMinUseGear_s{};
    gptr<const be<s32>> mMaxUseGear_s{};
    gptr<const be<s32>> mUseGearType_s{};
    gptr<const be<s32>> mAutoStopAndTurnMode_s{};
    gptr<const be<s32>> mMinGearAtAutoGearDown_s{};
    gptr<const be<f32>> mGoalDistanceTolerance_s{};
    gptr<const be<bool>> mCanUseHorseGearInput_s{};
    gptr<const be<bool>> mIsAutoGearDownEnabled_s{};
    gptr<const be<bool>> mHasToDecelerateNearGoal_s{};
    gptr<const be<bool>> mWaitUntilPathSucceeded_s{};
    be<s32> mSelectedGear{};
    be<u8> mHasReachedGoal{};
    BOTW_PAD(0x3d, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalMoveGuidedBase, mMinUseGear_s, 0x10);
        BOTW_CHECK_OFFSET(AnimalMoveGuidedBase, mMaxUseGear_s, 0x14);
        BOTW_CHECK_OFFSET(AnimalMoveGuidedBase, mUseGearType_s, 0x18);
        BOTW_CHECK_OFFSET(AnimalMoveGuidedBase, mAutoStopAndTurnMode_s, 0x1c);
        BOTW_CHECK_OFFSET(AnimalMoveGuidedBase, mMinGearAtAutoGearDown_s, 0x20);
        BOTW_CHECK_OFFSET(AnimalMoveGuidedBase, mGoalDistanceTolerance_s, 0x24);
        BOTW_CHECK_OFFSET(AnimalMoveGuidedBase, mCanUseHorseGearInput_s, 0x28);
        BOTW_CHECK_OFFSET(AnimalMoveGuidedBase, mIsAutoGearDownEnabled_s, 0x2c);
        BOTW_CHECK_OFFSET(AnimalMoveGuidedBase, mHasToDecelerateNearGoal_s, 0x30);
        BOTW_CHECK_OFFSET(AnimalMoveGuidedBase, mWaitUntilPathSucceeded_s, 0x34);
        BOTW_CHECK_OFFSET(AnimalMoveGuidedBase, mSelectedGear, 0x38);
        BOTW_CHECK_OFFSET(AnimalMoveGuidedBase, mHasReachedGoal, 0x3c);
    }
};
BOTW_CHECK_SIZE(AnimalMoveGuidedBase, 0x40);

} // namespace uking::action
