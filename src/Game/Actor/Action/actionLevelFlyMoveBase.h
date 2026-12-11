// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LevelFlyMoveBase : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mXZSpeed_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<f32>> mFinRotate_s{};
    gptr<const be<f32>> mHorizontalFinRadius_s{};
    gptr<const be<f32>> mVerticalFinLength_s{};
    gptr<const be<f32>> mTargetHeightOffset_s{};
    gptr<const be<f32>> mRotRatio_s{};
    gptr<const be<f32>> mRiseSpeed_s{};
    gptr<const be<f32>> mDownSpeed_s{};
    gptr<const be<f32>> mCheckStopSpeed_s{};
    gptr<const be<f32>> mVibrateMemoryStep_s{};
    gptr<const be<f32>> mVibrateCheckFrame_s{};
    gptr<const be<f32>> mVibrateStopCheck_s{};
    gptr<const be<bool>> mIsOverRise_s{};
    gptr<const be<bool>> mIsSlowDownNearGoal_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<void> mRefPosVibrateChecker_a{};
    BOTW_PAD(0x54, 0x6c);
    be<u32> mFlyHelper{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mXZSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mRotSpd_s, 0x14);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mFinRotate_s, 0x18);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mHorizontalFinRadius_s, 0x1c);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mVerticalFinLength_s, 0x20);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mTargetHeightOffset_s, 0x24);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mRotRatio_s, 0x28);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mRiseSpeed_s, 0x2c);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mDownSpeed_s, 0x30);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mCheckStopSpeed_s, 0x34);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mVibrateMemoryStep_s, 0x38);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mVibrateCheckFrame_s, 0x3c);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mVibrateStopCheck_s, 0x40);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mIsOverRise_s, 0x44);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mIsSlowDownNearGoal_s, 0x48);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mTargetPos_d, 0x4c);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mRefPosVibrateChecker_a, 0x50);
        BOTW_CHECK_OFFSET(LevelFlyMoveBase, mFlyHelper, 0xc0);
    }
};
BOTW_CHECK_SIZE(LevelFlyMoveBase, 0xc4);

} // namespace uking::action
