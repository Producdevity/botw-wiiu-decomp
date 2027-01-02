// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerActionClimb : public ksys::act::ai::Action {
  public:
    static PlayerActionClimb* construct(PlayerActionClimb* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x1b0]{};
    gptr<const be<s32>> mLockingAfterJumpCnt_s{};
    gptr<const be<s32>> mChargeJumpLevel1Frame_s{};
    gptr<const be<s32>> mChageJumpLevel2Frame_s{};
    gptr<const be<f32>> mRayCastOffsetY_s{};
    gptr<const be<f32>> mEndGroundAngle_s{};
    gptr<const be<f32>> mBodyFixedOffset_s{};
    gptr<const be<f32>> mRayCastLength_s{};
    gptr<const be<f32>> mDashAnmSpdRate_s{};
    gptr<const be<f32>> mFlickThresholdMin_s{};
    gptr<const be<f32>> mFlickThresholdMax_s{};
    gptr<const be<f32>> mFlickWaitToOverMaxTime_s{};
    gptr<const be<f32>> mFlickOverMaxToReturnTime_s{};
    gptr<const be<f32>> mStaminaDownAlways_s{};
    gptr<const be<f32>> mStaminaDownTriggerJump_s{};
    gptr<const be<f32>> mStaminaDownWait_s{};
    gptr<const be<f32>> mForceStartMoveVelYMin_s{};
    gptr<const be<f32>> mChargeJumpScaleMin_s{};
    gptr<const be<f32>> mChargeJumpScaleMax_s{};
    gptr<const be<f32>> mStaminaDownScaleInRain_s{};
    gptr<const be<f32>> mStaminaScaleTriggerJumpLv1_s{};
    gptr<const be<f32>> mStaminaScaleTriggerJumpLv2_s{};
    gptr<const be<f32>> mStaminaScaleTriggerJumpLv3_s{};
    gptr<const be<f32>> mJumpScaleWhenLitteleStamina_s{};
    gptr<const be<f32>> mNoiseMaxSpeedMove_s{};
    gptr<const be<f32>> mNoiseMaxValueMove_s{};
    gptr<const be<f32>> mNoiseMaxValueJump_s{};
    gptr<const be<f32>> mFallLimitWallAngle_s{};
    gptr<const be<f32>> mStaminaRateMovingUp_s{};
    gptr<const be<f32>> mStaminaRateMovingSide_s{};
    gptr<const be<f32>> mStaminaRateMovingDown_s{};
    gptr<const be<f32>> mStaminaRateSlopeCenter_s{};
    gptr<const be<f32>> mStaminaRateSlopeMin_s{};
    gptr<const be<f32>> mStaminaRateSlopeMax_s{};
    gptr<const be<f32>> mBodyDiffLengthMaxNormal_s{};
    gptr<const be<f32>> mBodyDiffLengthMaxJump_s{};
    gptr<const be<f32>> mEndWaitRate_s{};
    gptr<const be<f32>> mBaseCountSlipInRain_s{};
    gptr<const be<f32>> mRandomCountSlipInRain_s{};
    gptr<const be<f32>> mBaseSpeedSlipInRain_s{};
    gptr<const be<f32>> mRandomSpeedSlipInRain_s{};
    gptr<const be<f32>> mDownStaminaSlipInRain_s{};
    gptr<const be<f32>> mOcclusionCheckLength_s{};
    gptr<const be<f32>> mStaminaDownAlwaysMaxSpeed_s{};
    gptr<be<bool>> mEnableStartAnm_d{};
    gptr<be<bool>> mEnableClimbDown_d{};
    gptr<be<bool>> mFromParashawl_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerActionClimb, mLockingAfterJumpCnt_s, 0x1c0);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mChargeJumpLevel1Frame_s, 0x1c4);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mChageJumpLevel2Frame_s, 0x1c8);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mRayCastOffsetY_s, 0x1cc);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mEndGroundAngle_s, 0x1d0);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mBodyFixedOffset_s, 0x1d4);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mRayCastLength_s, 0x1d8);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mDashAnmSpdRate_s, 0x1dc);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mFlickThresholdMin_s, 0x1e0);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mFlickThresholdMax_s, 0x1e4);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mFlickWaitToOverMaxTime_s, 0x1e8);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mFlickOverMaxToReturnTime_s, 0x1ec);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mStaminaDownAlways_s, 0x1f0);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mStaminaDownTriggerJump_s, 0x1f4);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mStaminaDownWait_s, 0x1f8);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mForceStartMoveVelYMin_s, 0x1fc);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mChargeJumpScaleMin_s, 0x200);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mChargeJumpScaleMax_s, 0x204);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mStaminaDownScaleInRain_s, 0x208);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mStaminaScaleTriggerJumpLv1_s, 0x20c);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mStaminaScaleTriggerJumpLv2_s, 0x210);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mStaminaScaleTriggerJumpLv3_s, 0x214);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mJumpScaleWhenLitteleStamina_s, 0x218);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mNoiseMaxSpeedMove_s, 0x21c);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mNoiseMaxValueMove_s, 0x220);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mNoiseMaxValueJump_s, 0x224);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mFallLimitWallAngle_s, 0x228);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mStaminaRateMovingUp_s, 0x22c);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mStaminaRateMovingSide_s, 0x230);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mStaminaRateMovingDown_s, 0x234);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mStaminaRateSlopeCenter_s, 0x238);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mStaminaRateSlopeMin_s, 0x23c);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mStaminaRateSlopeMax_s, 0x240);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mBodyDiffLengthMaxNormal_s, 0x244);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mBodyDiffLengthMaxJump_s, 0x248);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mEndWaitRate_s, 0x24c);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mBaseCountSlipInRain_s, 0x250);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mRandomCountSlipInRain_s, 0x254);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mBaseSpeedSlipInRain_s, 0x258);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mRandomSpeedSlipInRain_s, 0x25c);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mDownStaminaSlipInRain_s, 0x260);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mOcclusionCheckLength_s, 0x264);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mStaminaDownAlwaysMaxSpeed_s, 0x268);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mEnableStartAnm_d, 0x26c);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mEnableClimbDown_d, 0x270);
        BOTW_CHECK_OFFSET(PlayerActionClimb, mFromParashawl_d, 0x274);
    }
};
BOTW_CHECK_SIZE(PlayerActionClimb, 0x278);

} // namespace uking::action
