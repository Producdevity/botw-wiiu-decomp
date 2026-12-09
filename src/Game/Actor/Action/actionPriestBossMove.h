// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PriestBossMove : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mWallHitLimitTime_s{};
    gptr<const be<s32>> mMoveAngCliffLimitTime_s{};
    gptr<const be<s32>> mNotMoveLimitTime_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mAccRatio_s{};
    gptr<const be<f32>> mInitRotSpd_s{};
    gptr<const be<f32>> mAccRotSpd_s{};
    gptr<const be<f32>> mMaxRotSpd_s{};
    gptr<const be<f32>> mFinRadius_s{};
    gptr<const be<f32>> mFinRotate_s{};
    gptr<const be<f32>> mFrontCliffDistance_s{};
    gptr<const be<f32>> mFrontCliffAngle_s{};
    gptr<const be<f32>> mJumpUpSpeedReduceRatio_s{};
    gptr<const be<f32>> mNotMoveDistanceThreshold_s{};
    gptr<const be<bool>> mFollowGround_s{};
    gptr<const be<bool>> mIgnoreLastCurve_s{};
    gptr<const be<bool>> mIgnoreDecelerationFrontCliff_s{};
    gptr<const be<bool>> mIgnoreMoveDirCoHit_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mMoveTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossMove, mWeaponIdx_s, 0x10);
        BOTW_CHECK_OFFSET(PriestBossMove, mWallHitLimitTime_s, 0x14);
        BOTW_CHECK_OFFSET(PriestBossMove, mMoveAngCliffLimitTime_s, 0x18);
        BOTW_CHECK_OFFSET(PriestBossMove, mNotMoveLimitTime_s, 0x1c);
        BOTW_CHECK_OFFSET(PriestBossMove, mSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(PriestBossMove, mAccRatio_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossMove, mInitRotSpd_s, 0x28);
        BOTW_CHECK_OFFSET(PriestBossMove, mAccRotSpd_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossMove, mMaxRotSpd_s, 0x30);
        BOTW_CHECK_OFFSET(PriestBossMove, mFinRadius_s, 0x34);
        BOTW_CHECK_OFFSET(PriestBossMove, mFinRotate_s, 0x38);
        BOTW_CHECK_OFFSET(PriestBossMove, mFrontCliffDistance_s, 0x3c);
        BOTW_CHECK_OFFSET(PriestBossMove, mFrontCliffAngle_s, 0x40);
        BOTW_CHECK_OFFSET(PriestBossMove, mJumpUpSpeedReduceRatio_s, 0x44);
        BOTW_CHECK_OFFSET(PriestBossMove, mNotMoveDistanceThreshold_s, 0x48);
        BOTW_CHECK_OFFSET(PriestBossMove, mFollowGround_s, 0x4c);
        BOTW_CHECK_OFFSET(PriestBossMove, mIgnoreLastCurve_s, 0x50);
        BOTW_CHECK_OFFSET(PriestBossMove, mIgnoreDecelerationFrontCliff_s, 0x54);
        BOTW_CHECK_OFFSET(PriestBossMove, mIgnoreMoveDirCoHit_s, 0x58);
        BOTW_CHECK_OFFSET(PriestBossMove, mASName_s, 0x5c);
        BOTW_CHECK_OFFSET(PriestBossMove, mMoveTargetPos_d, 0x64);
    }
};
BOTW_CHECK_SIZE(PriestBossMove, 0x68);

} // namespace uking::action
