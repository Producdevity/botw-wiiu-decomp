// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimalMoveBase : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mMinUseGear_s{};
    gptr<const be<s32>> mMaxUseGear_s{};
    gptr<const be<s32>> mUseGearType_s{};
    gptr<const be<s32>> mMinGearAtAutoGearDown_s{};
    gptr<const be<f32>> mGoalDistanceTolerance_s{};
    gptr<const be<bool>> mCanUseHorseGearInput_s{};
    gptr<const be<bool>> mIsAutoGearDownEnabled_s{};
    gptr<const be<bool>> mHasToDecelerateNearGoal_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<s32> mChosenGear{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalMoveBase, mMinUseGear_s, 0x10);
        BOTW_CHECK_OFFSET(AnimalMoveBase, mMaxUseGear_s, 0x14);
        BOTW_CHECK_OFFSET(AnimalMoveBase, mUseGearType_s, 0x18);
        BOTW_CHECK_OFFSET(AnimalMoveBase, mMinGearAtAutoGearDown_s, 0x1c);
        BOTW_CHECK_OFFSET(AnimalMoveBase, mGoalDistanceTolerance_s, 0x20);
        BOTW_CHECK_OFFSET(AnimalMoveBase, mCanUseHorseGearInput_s, 0x24);
        BOTW_CHECK_OFFSET(AnimalMoveBase, mIsAutoGearDownEnabled_s, 0x28);
        BOTW_CHECK_OFFSET(AnimalMoveBase, mHasToDecelerateNearGoal_s, 0x2c);
        BOTW_CHECK_OFFSET(AnimalMoveBase, mTargetPos_d, 0x30);
        BOTW_CHECK_OFFSET(AnimalMoveBase, mChosenGear, 0x34);
    }
};
BOTW_CHECK_SIZE(AnimalMoveBase, 0x38);

} // namespace uking::action
