// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PriestBossMove : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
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
    be<f32> mSpeed{};
    be<f32> mRotSpd{};
    be<f32> mWallHitTimer{};
    be<f32> mMoveAngCliffTimer{};
    be<f32> mField78{};
    be<f32> mField7c{};
    be<f32> mField80{};
    be<f32> mField84{};
    u8 mSub88[0x24]{};
    sead::Vector3f mPrevPos{};
    sead::Vector3f mTargetDir{};
    be<f32> mMaxRotSpd{};
    u8 mFirstCalc{};
    u8 mIsWeapon5{};
    BOTW_PAD(0xca, 0x02);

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
        BOTW_CHECK_OFFSET(PriestBossMove, mSpeed, 0x68);
        BOTW_CHECK_OFFSET(PriestBossMove, mRotSpd, 0x6c);
        BOTW_CHECK_OFFSET(PriestBossMove, mWallHitTimer, 0x70);
        BOTW_CHECK_OFFSET(PriestBossMove, mSub88, 0x88);
        BOTW_CHECK_OFFSET(PriestBossMove, mPrevPos, 0xac);
        BOTW_CHECK_OFFSET(PriestBossMove, mTargetDir, 0xb8);
        BOTW_CHECK_OFFSET(PriestBossMove, mMaxRotSpd, 0xc4);
        BOTW_CHECK_OFFSET(PriestBossMove, mFirstCalc, 0xc8);
        BOTW_CHECK_OFFSET(PriestBossMove, mIsWeapon5, 0xc9);
    }
};
BOTW_CHECK_SIZE(PriestBossMove, 0xcc);

} // namespace uking::action
