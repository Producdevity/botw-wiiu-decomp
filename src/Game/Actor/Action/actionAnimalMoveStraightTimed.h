// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimalMoveStraightTimed : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mFramesUntilFinish_s{};
    gptr<const be<s32>> mMinUseGear_s{};
    gptr<const be<s32>> mMaxUseGear_s{};
    gptr<const be<s32>> mUseGearType_s{};
    gptr<const be<s32>> mMinGearAtAutoGearDown_s{};
    gptr<const be<f32>> mLOSCheckTimeAhead_s{};
    gptr<const be<bool>> mIsFinishOnLOSCheckFail_s{};
    gptr<const be<bool>> mUseDesiredMoveDir_s{};
    gptr<const be<bool>> mIsAutoGearDownEnabled_s{};
    be<f32> mTimer{};
    be<f32> mInitTimer{};
    be<f32> mElapsed{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalMoveStraightTimed, mFramesUntilFinish_s, 0x10);
        BOTW_CHECK_OFFSET(AnimalMoveStraightTimed, mMinUseGear_s, 0x14);
        BOTW_CHECK_OFFSET(AnimalMoveStraightTimed, mMaxUseGear_s, 0x18);
        BOTW_CHECK_OFFSET(AnimalMoveStraightTimed, mUseGearType_s, 0x1c);
        BOTW_CHECK_OFFSET(AnimalMoveStraightTimed, mMinGearAtAutoGearDown_s, 0x20);
        BOTW_CHECK_OFFSET(AnimalMoveStraightTimed, mLOSCheckTimeAhead_s, 0x24);
        BOTW_CHECK_OFFSET(AnimalMoveStraightTimed, mIsFinishOnLOSCheckFail_s, 0x28);
        BOTW_CHECK_OFFSET(AnimalMoveStraightTimed, mUseDesiredMoveDir_s, 0x2c);
        BOTW_CHECK_OFFSET(AnimalMoveStraightTimed, mIsAutoGearDownEnabled_s, 0x30);
        BOTW_CHECK_OFFSET(AnimalMoveStraightTimed, mTimer, 0x34);
        BOTW_CHECK_OFFSET(AnimalMoveStraightTimed, mInitTimer, 0x38);
        BOTW_CHECK_OFFSET(AnimalMoveStraightTimed, mElapsed, 0x3c);
    }
};
BOTW_CHECK_SIZE(AnimalMoveStraightTimed, 0x40);

} // namespace uking::action
