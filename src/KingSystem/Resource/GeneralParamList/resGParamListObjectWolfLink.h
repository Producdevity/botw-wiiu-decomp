// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectWolfLink : public GParamListObject {
  public:
    GParamListObjectWolfLink();

    agl::utl::Parameter<f32> mNeckSpeedWait;
    agl::utl::Parameter<f32> mNeckRateWait;
    agl::utl::Parameter<f32> mNeckSpeedShiekSensor;
    agl::utl::Parameter<f32> mNeckRateShiekSensor;
    agl::utl::Parameter<f32> mNeckSpeedFollow;
    agl::utl::Parameter<f32> mNeckRateFollow;
    agl::utl::Parameter<f32> mNeckSpeedBattle;
    agl::utl::Parameter<f32> mNeckRateBattle;
    agl::utl::Parameter<f32> mNeckSpeedHeal;
    agl::utl::Parameter<f32> mNeckRateHeal;
    agl::utl::Parameter<f32> mBattleRange;
    agl::utl::Parameter<f32> mHealRange;
    agl::utl::Parameter<f32> mHuntRange;
    agl::utl::Parameter<f32> mHowlRange;
    agl::utl::Parameter<f32> mMaxHeightAttackable;
    agl::utl::Parameter<f32> mMaxHeightHealable;
    agl::utl::Parameter<f32> mNavMeshSearchRadius;
    agl::utl::Parameter<f32> mCanReachPlayerNavMeshSearchRadius;
    agl::utl::Parameter<f32> mSubmergedDepth;
    agl::utl::Parameter<f32> mUtilityLifeToHunt;
    agl::utl::Parameter<f32> mUtilityDangerDistMin;
    agl::utl::Parameter<f32> mUtilityDangerDistMax;
    agl::utl::Parameter<f32> mUtilityConstant;
    agl::utl::Parameter<f32> mChainAttackChargeMin;
    agl::utl::Parameter<f32> mChainAttackChargeMax;
    agl::utl::Parameter<f32> mLookAtCooldownWait;
    agl::utl::Parameter<f32> mLookAtCooldownWaitRand;
    agl::utl::Parameter<f32> mLookAtCounterWait;
    agl::utl::Parameter<f32> mLookAtCounterWaitRand;
    agl::utl::Parameter<f32> mLookAtCooldownRun;
    agl::utl::Parameter<f32> mLookAtCooldownRunRand;
    agl::utl::Parameter<f32> mLookAtCounterRun;
    agl::utl::Parameter<f32> mLookAtCounterRunRand;
    agl::utl::Parameter<f32> mAttackCounterLength;
    agl::utl::Parameter<f32> mAttackCounterRand;
    agl::utl::Parameter<f32> mHowlCooldownCounterLength;
    agl::utl::Parameter<f32> mHowlCooldownCounterRand;
    agl::utl::Parameter<f32> mHealCooldownCounterLength;
    agl::utl::Parameter<f32> mHealCooldownCounterRand;
    agl::utl::Parameter<f32> mFailPathCooldownCounterLength;
    agl::utl::Parameter<f32> mFailPathCooldownCounterRand;
    agl::utl::Parameter<f32> mRetargetCooldownCounterLength;
    agl::utl::Parameter<f32> mRetargetCooldownCounterRand;
    agl::utl::Parameter<f32> mAfterTargetDeathCounterLength;
    agl::utl::Parameter<f32> mAfterTargetDeathCounterRand;
    agl::utl::Parameter<f32> mLostTargetCounterLength;
    agl::utl::Parameter<f32> mLostTargetCounterRand;
    agl::utl::Parameter<f32> mInvinceableCounterLength;
    agl::utl::Parameter<f32> mInvinceableCounterRand;
    agl::utl::Parameter<f32> mCallDelayMinLength;
    agl::utl::Parameter<f32> mCallOverrideCounterLength;
    agl::utl::Parameter<f32> mGiveUpShiekSensorLength;
    agl::utl::Parameter<f32> mRetryShiekSensorLength;
    agl::utl::Parameter<f32> mBattleWallHitLength;
    agl::utl::Parameter<f32> mFollowRetryLength;
    agl::utl::Parameter<f32> mPowerUpFoodLength;
    agl::utl::Parameter<f32> mSafePosFailCounter;
    agl::utl::Parameter<f32> mRestrictedTargetTimeNormal;
    agl::utl::Parameter<f32> mRestrictedTargetTimeSpecial;
    agl::utl::Parameter<s32> mPowerUpFoodAttackMod;
    agl::utl::Parameter<f32> mPowerUpFoodChainAttackCharge;
    agl::utl::Parameter<s32> mVSStalfosCritChance;
    agl::utl::Parameter<f32> mAttackBase;
    agl::utl::Parameter<f32> mAttackHeartMod;
    agl::utl::Parameter<f32> mDefenseBase;
    agl::utl::Parameter<f32> mDefenseHeartMod;
};
BOTW_CHECK_SIZE(GParamListObjectWolfLink, 0x440);

inline GParamListObjectWolfLink::GParamListObjectWolfLink() {
    auto* const obj = &mObj;

    mNeckSpeedWait.init(0.025f, "NeckSpeedWait", "", obj);
    mNeckRateWait.init(0.7f, "NeckRateWait", "", obj);
    mNeckSpeedShiekSensor.init(0.1f, "NeckSpeedShiekSensor", "", obj);
    mNeckRateShiekSensor.init(0.45f, "NeckRateShiekSensor", "", obj);
    mNeckSpeedFollow.init(0.4f, "NeckSpeedFollow", "", obj);
    mNeckRateFollow.init(0.45f, "NeckRateFollow", "", obj);
    mNeckSpeedBattle.init(0.3f, "NeckSpeedBattle", "", obj);
    mNeckRateBattle.init(0.45f, "NeckRateBattle", "", obj);
    mNeckSpeedHeal.init(0.0f, "NeckSpeedHeal", "", obj);
    mNeckRateHeal.init(0.1f, "NeckRateHeal", "", obj);
    mBattleRange.init(30.0f, "BattleRange", "", obj);
    mHealRange.init(30.0f, "HealRange", "", obj);
    mHuntRange.init(30.0f, "HuntRange", "", obj);
    mHowlRange.init(60.0f, "HowlRange", "", obj);
    mMaxHeightAttackable.init(1.6f, "MaxHeightAttackable", "", obj);
    mMaxHeightHealable.init(1.5f, "MaxHeightHealable", "", obj);
    mNavMeshSearchRadius.init(6.0f, "NavMeshSearchRadius", "", obj);
    mCanReachPlayerNavMeshSearchRadius.init(2.0f, "CanReachPlayerNavMeshSearchRadius", "", obj);
    mSubmergedDepth.init(1.0f, "SubmergedDepth", "", obj);
    mUtilityLifeToHunt.init(0.3f, "UtilityLifeToHunt", "", obj);
    mUtilityDangerDistMin.init(5.0f, "UtilityDangerDistMin", "", obj);
    mUtilityDangerDistMax.init(20.0f, "UtilityDangerDistMax", "", obj);
    mUtilityConstant.init(0.1f, "UtilityConstant", "", obj);
    mChainAttackChargeMin.init(7.0f, "ChainAttackChargeMin", "", obj);
    mChainAttackChargeMax.init(10.0f, "ChainAttackChargeMax", "", obj);
    mLookAtCooldownWait.init(150.0f, "LookAtCooldownWait", "", obj);
    mLookAtCooldownWaitRand.init(60.0f, "LookAtCooldownWaitRand", "", obj);
    mLookAtCounterWait.init(10.0f, "LookAtCounterWait", "", obj);
    mLookAtCounterWaitRand.init(40.0f, "LookAtCounterWaitRand", "", obj);
    mLookAtCooldownRun.init(150.0f, "LookAtCooldownRun", "", obj);
    mLookAtCooldownRunRand.init(60.0f, "LookAtCooldownRunRand", "", obj);
    mLookAtCounterRun.init(10.0f, "LookAtCounterRun", "", obj);
    mLookAtCounterRunRand.init(40.0f, "LookAtCounterRunRand", "", obj);
    mAttackCounterLength.init(30.0f, "AttackCounterLength", "", obj);
    mAttackCounterRand.init(30.0f, "AttackCounterRand", "", obj);
    mHowlCooldownCounterLength.init(1600.0f, "HowlCooldownCounterLength", "", obj);
    mHowlCooldownCounterRand.init(600.0f, "HowlCooldownCounterRand", "", obj);
    mHealCooldownCounterLength.init(0.0f, "HealCooldownCounterLength", "", obj);
    mHealCooldownCounterRand.init(0.0f, "HealCooldownCounterRand", "", obj);
    mFailPathCooldownCounterLength.init(120.0f, "FailPathCooldownCounterLength", "", obj);
    mFailPathCooldownCounterRand.init(0.0f, "FailPathCooldownCounterRand", "", obj);
    mRetargetCooldownCounterLength.init(30.0f, "RetargetCooldownCounterLength", "", obj);
    mRetargetCooldownCounterRand.init(0.0f, "RetargetCooldownCounterRand", "", obj);
    mAfterTargetDeathCounterLength.init(30.0f, "AfterTargetDeathCounterLength", "", obj);
    mAfterTargetDeathCounterRand.init(30.0f, "AfterTargetDeathCounterRand", "", obj);
    mLostTargetCounterLength.init(25.0f, "LostTargetCounterLength", "", obj);
    mLostTargetCounterRand.init(0.0f, "LostTargetCounterRand", "", obj);
    mInvinceableCounterLength.init(90.0f, "InvinceableCounterLength", "", obj);
    mInvinceableCounterRand.init(30.0f, "InvinceableCounterRand", "", obj);
    mCallDelayMinLength.init(10.0f, "CallDelayMinLength", "", obj);
    mCallOverrideCounterLength.init(900.0f, "CallOverrideCounterLength", "", obj);
    mGiveUpShiekSensorLength.init(300.0f, "GiveUpShiekSensorLength", "", obj);
    mRetryShiekSensorLength.init(900.0f, "RetryShiekSensorLength", "", obj);
    mBattleWallHitLength.init(10.0f, "BattleWallHitLength", "", obj);
    mFollowRetryLength.init(30.0f, "FollowRetryLength", "", obj);
    mPowerUpFoodLength.init(3600.0f, "PowerUpFoodLength", "", obj);
    mSafePosFailCounter.init(3600.0f, "SafePosFailCounter", "", obj);
    mRestrictedTargetTimeNormal.init(300.0f, "RestrictedTargetTimeNormal", "", obj);
    mRestrictedTargetTimeSpecial.init(500.0f, "RestrictedTargetTimeSpecial", "", obj);
    mPowerUpFoodAttackMod.init(5, "PowerUpFoodAttackMod", "", obj);
    mPowerUpFoodChainAttackCharge.init(25.0f, "PowerUpFoodChainAttackCharge", "", obj);
    mVSStalfosCritChance.init(10, "VSStalfosCritChance", "", obj);
    mAttackBase.init(10.0f, "AttackBase", "", obj);
    mAttackHeartMod.init(0.5f, "AttackHeartMod", "", obj);
    mDefenseBase.init(3.0f, "DefenseBase", "", obj);
    mDefenseHeartMod.init(0.5f, "DefenseHeartMod", "", obj);
}

} // namespace ksys::res
