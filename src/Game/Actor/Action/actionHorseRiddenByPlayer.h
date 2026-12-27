// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseRiddenByPlayer : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mMaxAcceleration_s{};
    gptr<const be<f32>> mSlideToCurveRatio_s{};
    gptr<const be<f32>> mTiredFramesAfterGearTop_s{};
    gptr<const be<f32>> mCheckFramesSootheAtFirstRun_s{};
    gptr<const be<f32>> mCheckFramesSootheAfterRun_s{};
    gptr<const be<f32>> mCheckFramesSootheAfterGearTop_s{};
    gptr<const be<f32>> mCheckFramesSootheAfterJump_s{};
    gptr<const be<f32>> mCheckFramesSootheAfterResist_s{};
    gptr<const be<f32>> mCheckFramesAccInputAfterResist_s{};
    gptr<const be<f32>> mMinFramesForRunSoothe_s{};
    gptr<const be<f32>> mFamiliarityEffectDelayFrames_s{};
    gptr<const be<f32>> mChargeRecoveryFrames_s{};
    gptr<const be<f32>> mChargeRecoveryFramesSecondly_s{};
    gptr<const be<f32>> mChargePenaltyFrames_s{};
    gptr<const be<f32>> mSwitchFramesByTemperature_s{};
    gptr<const be<f32>> mForwardBentFramesAtGearTop_s{};
    gptr<const be<f32>> mFallHeightForPlayingAS_s{};
    gptr<const be<f32>> mFallHeightForPlayingASInRunning_s{};
    gptr<const be<f32>> mFallRayCastLength_s{};
    gptr<const be<f32>> mFamiliarityThresholdOfRailTrace_s{};
    gptr<const be<f32>> mFamiliarityThresholdOfResist_s{};
    gptr<const be<f32>> mFamiliarityThresholdOfWaitAngry_s{};
    gptr<const be<f32>> mResistGearDownProbability_s{};
    gptr<const be<f32>> mResistChangeSteeringProbability_s{};
    gptr<const be<f32>> mResistChangeSteeringMinFrames_s{};
    gptr<const be<f32>> mResistChangeSteeringMaxFrames_s{};
    gptr<const be<f32>> mResistChangeSteeringInputRange_s{};
    gptr<const be<f32>> mFramesPlayAngryWhileResist_s{};
    gptr<const be<f32>> mDelayFramesResistGearDown_s{};
    gptr<const be<f32>> mDelayFramesResistChangeSteering_s{};
    gptr<const be<f32>> mStressDecBySoothe_s{};
    gptr<const be<f32>> mStressIncByImpossibleAcc_s{};
    gptr<const be<f32>> mStressIncByEnemy_s{};
    gptr<const be<f32>> mStressIncByDamage_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mMaxAcceleration_s, 0x10);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mSlideToCurveRatio_s, 0x14);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mTiredFramesAfterGearTop_s, 0x18);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mCheckFramesSootheAtFirstRun_s, 0x1c);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mCheckFramesSootheAfterRun_s, 0x20);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mCheckFramesSootheAfterGearTop_s, 0x24);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mCheckFramesSootheAfterJump_s, 0x28);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mCheckFramesSootheAfterResist_s, 0x2c);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mCheckFramesAccInputAfterResist_s, 0x30);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mMinFramesForRunSoothe_s, 0x34);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mFamiliarityEffectDelayFrames_s, 0x38);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mChargeRecoveryFrames_s, 0x3c);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mChargeRecoveryFramesSecondly_s, 0x40);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mChargePenaltyFrames_s, 0x44);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mSwitchFramesByTemperature_s, 0x48);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mForwardBentFramesAtGearTop_s, 0x4c);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mFallHeightForPlayingAS_s, 0x50);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mFallHeightForPlayingASInRunning_s, 0x54);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mFallRayCastLength_s, 0x58);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mFamiliarityThresholdOfRailTrace_s, 0x5c);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mFamiliarityThresholdOfResist_s, 0x60);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mFamiliarityThresholdOfWaitAngry_s, 0x64);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mResistGearDownProbability_s, 0x68);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mResistChangeSteeringProbability_s, 0x6c);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mResistChangeSteeringMinFrames_s, 0x70);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mResistChangeSteeringMaxFrames_s, 0x74);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mResistChangeSteeringInputRange_s, 0x78);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mFramesPlayAngryWhileResist_s, 0x7c);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mDelayFramesResistGearDown_s, 0x80);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mDelayFramesResistChangeSteering_s, 0x84);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mStressDecBySoothe_s, 0x88);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mStressIncByImpossibleAcc_s, 0x8c);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mStressIncByEnemy_s, 0x90);
        BOTW_CHECK_OFFSET(HorseRiddenByPlayer, mStressIncByDamage_s, 0x94);
    }
};
BOTW_CHECK_SIZE(HorseRiddenByPlayer, 0x98);

} // namespace uking::action
