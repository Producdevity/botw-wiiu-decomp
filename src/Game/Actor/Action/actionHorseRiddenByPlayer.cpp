// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRiddenByPlayer.h"

namespace uking::action {

bool HorseRiddenByPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489480u, 0x1048947cu, 0x1006cd34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006cd24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006cd14u>>(type);
}

bool HorseRiddenByPlayer::init_(sead::Heap* heap) { return true; }

void HorseRiddenByPlayer::loadParams_() {
    getStaticParam(&mMaxAcceleration_s, "MaxAcceleration");
    getStaticParam(&mSlideToCurveRatio_s, "SlideToCurveRatio");
    getStaticParam(&mTiredFramesAfterGearTop_s, "TiredFramesAfterGearTop");
    getStaticParam(&mCheckFramesSootheAtFirstRun_s, "CheckFramesSootheAtFirstRun");
    getStaticParam(&mCheckFramesSootheAfterRun_s, "CheckFramesSootheAfterRun");
    getStaticParam(&mCheckFramesSootheAfterGearTop_s, "CheckFramesSootheAfterGearTop");
    getStaticParam(&mCheckFramesSootheAfterJump_s, "CheckFramesSootheAfterJump");
    getStaticParam(&mCheckFramesSootheAfterResist_s, "CheckFramesSootheAfterResist");
    getStaticParam(&mCheckFramesAccInputAfterResist_s, "CheckFramesAccInputAfterResist");
    getStaticParam(&mMinFramesForRunSoothe_s, "MinFramesForRunSoothe");
    getStaticParam(&mFamiliarityEffectDelayFrames_s, "FamiliarityEffectDelayFrames");
    getStaticParam(&mChargeRecoveryFrames_s, "ChargeRecoveryFrames");
    getStaticParam(&mChargeRecoveryFramesSecondly_s, "ChargeRecoveryFramesSecondly");
    getStaticParam(&mChargePenaltyFrames_s, "ChargePenaltyFrames");
    getStaticParam(&mSwitchFramesByTemperature_s, "SwitchFramesByTemperature");
    getStaticParam(&mForwardBentFramesAtGearTop_s, "ForwardBentFramesAtGearTop");
    getStaticParam(&mFallHeightForPlayingAS_s, "FallHeightForPlayingAS");
    getStaticParam(&mFallHeightForPlayingASInRunning_s, "FallHeightForPlayingASInRunning");
    getStaticParam(&mFallRayCastLength_s, "FallRayCastLength");
    getStaticParam(&mFamiliarityThresholdOfRailTrace_s, "FamiliarityThresholdOfRailTrace");
    getStaticParam(&mFamiliarityThresholdOfResist_s, "FamiliarityThresholdOfResist");
    getStaticParam(&mFamiliarityThresholdOfWaitAngry_s, "FamiliarityThresholdOfWaitAngry");
    getStaticParam(&mResistGearDownProbability_s, "ResistGearDownProbability");
    getStaticParam(&mResistChangeSteeringProbability_s, "ResistChangeSteeringProbability");
    getStaticParam(&mResistChangeSteeringMinFrames_s, "ResistChangeSteeringMinFrames");
    getStaticParam(&mResistChangeSteeringMaxFrames_s, "ResistChangeSteeringMaxFrames");
    getStaticParam(&mResistChangeSteeringInputRange_s, "ResistChangeSteeringInputRange");
    getStaticParam(&mFramesPlayAngryWhileResist_s, "FramesPlayAngryWhileResist");
    getStaticParam(&mDelayFramesResistGearDown_s, "DelayFramesResistGearDown");
    getStaticParam(&mDelayFramesResistChangeSteering_s, "DelayFramesResistChangeSteering");
    getStaticParam(&mStressDecBySoothe_s, "StressDecBySoothe");
    getStaticParam(&mStressIncByImpossibleAcc_s, "StressIncByImpossibleAcc");
    getStaticParam(&mStressIncByEnemy_s, "StressIncByEnemy");
    getStaticParam(&mStressIncByDamage_s, "StressIncByDamage");
}

BOTW_EXPORT(0x022951f8, &HorseRiddenByPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0229535c, &HorseRiddenByPlayer::init_);
BOTW_EXPORT(0x022943d0, &HorseRiddenByPlayer::loadParams_);

} // namespace uking::action
