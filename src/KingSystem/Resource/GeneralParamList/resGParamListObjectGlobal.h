// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectGlobal : public GParamListObject {
  public:
    GParamListObjectGlobal();

    agl::utl::Parameter<f32> mEnemyLifeGageDist;
    agl::utl::Parameter<f32> mEnemyNoSkitDist;
    agl::utl::Parameter<f32> mEnemyWeaponPickAllowDist;
    agl::utl::Parameter<s32> mEnemyWeaponPickForbidTime;
    agl::utl::Parameter<f32> mEnemyAnimalNoDamageDist;
    agl::utl::Parameter<f32> mEnemyNearCraeteIDDelay;
    agl::utl::Parameter<s32> mEnemyForceTiredLODCount;
    agl::utl::Parameter<s32> mEnemyForceTiredNoSightLODCount;
    agl::utl::Parameter<s32> mEnemyForceWarpReturnLODCount;
    agl::utl::Parameter<f32> mSilentAttackAng;
    agl::utl::Parameter<f32> mSilentAttackRatio;
    agl::utl::Parameter<s32> mBlownOffPlayerAtkDelay;
    agl::utl::Parameter<f32> mJustAvoidAcceptWpRangeSS;
    agl::utl::Parameter<f32> mJustAvoidAcceptWpRangeLS;
    agl::utl::Parameter<f32> mJustAvoidAcceptWpRangeSP;
    agl::utl::Parameter<s32> mForceNoticeEnemyCount;
    agl::utl::Parameter<f32> mForceNoticeEnemyDist;
    agl::utl::Parameter<s32> mWeaponRickeyLife;
    agl::utl::Parameter<f32> mWeaponDropRotSpd;
    agl::utl::Parameter<s32> mShieldRideBaseFrame;
    agl::utl::Parameter<s32> mShieldRideHitBaseDamage;
    agl::utl::Parameter<f32> mShieldDamageratio;
    agl::utl::Parameter<f32> mShieldSurfMasterFrictionRatio;
    agl::utl::Parameter<f32> mLoudNoiseRadius;
    agl::utl::Parameter<f32> mImpulse2DamageRatio;
    agl::utl::Parameter<f32> mIceMeltSpeedOnContactFire;
    agl::utl::Parameter<f32> mCriticalAttackRatio;
    agl::utl::Parameter<f32> mBooerangAttackRatio;
    agl::utl::Parameter<f32> mHitImpulseClampMax;
    agl::utl::Parameter<f32> mDropItemVelXZFromBomb;
    agl::utl::Parameter<f32> mDropItemVelYFromBomb;
    agl::utl::Parameter<f32> mDropItemVelRandomFromBomb;
    agl::utl::Parameter<f32> mDropItemAngVelFromBomb;
    agl::utl::Parameter<f32> mDropItemAngVelRandomFromBomb;
    agl::utl::Parameter<f32> mDropItemVelXZSmall;
    agl::utl::Parameter<f32> mDropItemVelYSmall;
    agl::utl::Parameter<f32> mDropItemVelRandomSmall;
    agl::utl::Parameter<f32> mDropItemAngVelSmall;
    agl::utl::Parameter<f32> mDropItemAngVelRandomSmall;
    agl::utl::Parameter<f32> mDropItemVelXZLarge;
    agl::utl::Parameter<f32> mDropItemVelYLarge;
    agl::utl::Parameter<f32> mDropItemVelRandomLarge;
    agl::utl::Parameter<f32> mDropItemAngVelLarge;
    agl::utl::Parameter<f32> mDropItemAngVelRandomLarge;
    agl::utl::Parameter<f32> mDropItemVelXZRupeeRabbit;
    agl::utl::Parameter<f32> mDropItemVelYRupeeRabbit;
    agl::utl::Parameter<f32> mDropItemVelRandomRupeeRabbit;
    agl::utl::Parameter<f32> mDropItemVelXZItemRupeeOnly;
    agl::utl::Parameter<f32> mDropItemVelYItemRupeeOnly;
    agl::utl::Parameter<f32> mDropItemVelRandomItemRupeeOnly;
    agl::utl::Parameter<f32> mDropItemInvincibleTime;
    agl::utl::Parameter<sead::Vector3f> mTreeWeaponEquipTransOffset;
    agl::utl::Parameter<sead::Vector3f> mTreeWeaponEquipRotOffset;
    agl::utl::Parameter<f32> mWetRatioToDie;
    agl::utl::Parameter<f32> mEnvWetRatioToDie;
    agl::utl::Parameter<f32> mNPCTurnAngleDiff;
    agl::utl::Parameter<s32> mNPCWaitFrameAfterEvent;
    agl::utl::Parameter<f32> mNPCIgnorePlayerTime;
    agl::utl::Parameter<f32> mNPCCancelIgnorePlayerTime;
    agl::utl::Parameter<f32> mNPCOpenDoorDistance;
    agl::utl::Parameter<f32> mNPCWalkRateOnSandAndSnow;
    agl::utl::Parameter<f32> mNPCDownVerticallyAngle;
    agl::utl::Parameter<f32> mGerudoQueenSafetyAreaRadius;
    agl::utl::Parameter<s32> mCreateFairyLimitCount;
    agl::utl::Parameter<f32> mTerrorRegistSpeed;
    agl::utl::Parameter<f32> mTerrorUnregistSpeed;
    agl::utl::Parameter<s32> mTerrorRegistTimer;
    agl::utl::Parameter<f32> mTerrorRadiusOffset;
    agl::utl::Parameter<s32> mSpeedTerrorLevel;
    agl::utl::Parameter<s32> mSpeedTerrorLevelHuge;
    agl::utl::Parameter<f32> mSpeedTerrorLevelCheckRadius;
    agl::utl::Parameter<f32> mAtDirTypeAffectRatio;
    agl::utl::Parameter<f32> mRainyAwnHearingLevel;
    agl::utl::Parameter<f32> mHorseBindOffsetYOfMaleUMii;
    agl::utl::Parameter<f32> mHorseBindOffsetYOfFemaleUMii;
    agl::utl::Parameter<sead::Vector3f> mHorseFamiliarityIncreasePerFrame;
    agl::utl::Parameter<sead::Vector3f> mHorseFamiliarityIncreaseSootheAtFirstRun;
    agl::utl::Parameter<sead::Vector3f> mHorseFamiliarityIncreaseSootheAfterRun;
    agl::utl::Parameter<sead::Vector3f> mHorseFamiliarityIncreaseSootheAfterGearTop;
    agl::utl::Parameter<sead::Vector3f> mHorseFamiliarityIncreaseSootheAfterJump;
    agl::utl::Parameter<sead::Vector3f> mHorseFamiliarityIncreaseSootheWhileResisting;
    agl::utl::Parameter<sead::Vector3f> mHorseFamiliarityIncreaseEat;
    agl::utl::Parameter<sead::Vector3f> mHorseAlertProbability;
    agl::utl::Parameter<sead::Vector3f> mHorseAlertFramesMin;
    agl::utl::Parameter<sead::Vector3f> mHorseAlertFramesMax;
    agl::utl::Parameter<s32> mHorseExtraChargeNum;
    agl::utl::Parameter<f32> mPlayerGrabThrowDiffRate;
};
BOTW_CHECK_SIZE(GParamListObjectGlobal, 0x5f0);

inline GParamListObjectGlobal::GParamListObjectGlobal() {
    auto* const obj = &mObj;

    mEnemyLifeGageDist.init(60.0f, "EnemyLifeGageDist", "", obj);
    mEnemyNoSkitDist.init(0.0f, "EnemyNoSkitDist", "", obj);
    mEnemyWeaponPickAllowDist.init(5.0f, "EnemyWeaponPickAllowDist", "", obj);
    mEnemyWeaponPickForbidTime.init(30, "EnemyWeaponPickForbidTime", "", obj);
    mEnemyAnimalNoDamageDist.init(70.0f, "EnemyAnimalNoDamageDist", "", obj);
    mEnemyNearCraeteIDDelay.init(30.0f, "EnemyNearCraeteIDDelay", "", obj);
    mEnemyForceTiredLODCount.init(60, "EnemyForceTiredLODCount", "", obj);
    mEnemyForceTiredNoSightLODCount.init(240, "EnemyForceTiredNoSightLODCount", "", obj);
    mEnemyForceWarpReturnLODCount.init(240, "EnemyForceWarpReturnLODCount", "", obj);
    mSilentAttackAng.init(0.0f, "SilentAttackAng", "", obj);
    mSilentAttackRatio.init(2.0f, "SilentAttackRatio", "", obj);
    mBlownOffPlayerAtkDelay.init(30, "BlownOffPlayerAtkDelay", "", obj);
    mJustAvoidAcceptWpRangeSS.init(1.6f, "JustAvoidAcceptWpRangeSS", "", obj);
    mJustAvoidAcceptWpRangeLS.init(1.8f, "JustAvoidAcceptWpRangeLS", "", obj);
    mJustAvoidAcceptWpRangeSP.init(5.0f, "JustAvoidAcceptWpRangeSP", "", obj);
    mForceNoticeEnemyCount.init(3, "ForceNoticeEnemyCount", "", obj);
    mForceNoticeEnemyDist.init(50.0f, "ForceNoticeEnemyDist", "", obj);
    mWeaponRickeyLife.init(3, "WeaponRickeyLife", "", obj);
    mWeaponDropRotSpd.init(30.0f, "WeaponDropRotSpd", "", obj);
    mShieldRideBaseFrame.init(60, "ShieldRideBaseFrame", "", obj);
    mShieldRideHitBaseDamage.init(1, "ShieldRideHitBaseDamage", "", obj);
    mShieldDamageratio.init(0.2f, "ShieldDamageratio", "", obj);
    mShieldSurfMasterFrictionRatio.init(0.2f, "ShieldSurfMasterFrictionRatio", "", obj);
    mLoudNoiseRadius.init(80.0f, "LoudNoiseRadius", "", obj);
    mImpulse2DamageRatio.init(0.004f, "Impulse2DamageRatio", "", obj);
    mIceMeltSpeedOnContactFire.init(2.0f, "IceMeltSpeedOnContactFire", "", obj);
    mCriticalAttackRatio.init(4.0f, "CriticalAttackRatio", "", obj);
    mBooerangAttackRatio.init(1.5f, "BooerangAttackRatio", "", obj);
    mHitImpulseClampMax.init(20.0f, "HitImpulseClampMax", "", obj);
    mDropItemVelXZFromBomb.init(0.4f, "DropItemVelXZFromBomb", "", obj);
    mDropItemVelYFromBomb.init(0.05f, "DropItemVelYFromBomb", "", obj);
    mDropItemVelRandomFromBomb.init(0.1f, "DropItemVelRandomFromBomb", "", obj);
    mDropItemAngVelFromBomb.init(5.0f, "DropItemAngVelFromBomb", "", obj);
    mDropItemAngVelRandomFromBomb.init(0.5f, "DropItemAngVelRandomFromBomb", "", obj);
    mDropItemVelXZSmall.init(0.075f, "DropItemVelXZSmall", "", obj);
    mDropItemVelYSmall.init(0.05f, "DropItemVelYSmall", "", obj);
    mDropItemVelRandomSmall.init(0.1f, "DropItemVelRandomSmall", "", obj);
    mDropItemAngVelSmall.init(5.0f, "DropItemAngVelSmall", "", obj);
    mDropItemAngVelRandomSmall.init(0.5f, "DropItemAngVelRandomSmall", "", obj);
    mDropItemVelXZLarge.init(0.2f, "DropItemVelXZLarge", "", obj);
    mDropItemVelYLarge.init(0.05f, "DropItemVelYLarge", "", obj);
    mDropItemVelRandomLarge.init(0.1f, "DropItemVelRandomLarge", "", obj);
    mDropItemAngVelLarge.init(5.0f, "DropItemAngVelLarge", "", obj);
    mDropItemAngVelRandomLarge.init(0.5f, "DropItemAngVelRandomLarge", "", obj);
    mDropItemVelXZRupeeRabbit.init(0.25f, "DropItemVelXZRupeeRabbit", "", obj);
    mDropItemVelYRupeeRabbit.init(0.1f, "DropItemVelYRupeeRabbit", "", obj);
    mDropItemVelRandomRupeeRabbit.init(0.05f, "DropItemVelRandomRupeeRabbit", "", obj);
    mDropItemVelXZItemRupeeOnly.init(0.1f, "DropItemVelXZItemRupeeOnly", "", obj);
    mDropItemVelYItemRupeeOnly.init(0.1f, "DropItemVelYItemRupeeOnly", "", obj);
    mDropItemVelRandomItemRupeeOnly.init(0.05f, "DropItemVelRandomItemRupeeOnly", "", obj);
    mDropItemInvincibleTime.init(30.0f, "DropItemInvincibleTime", "", obj);
    mTreeWeaponEquipTransOffset.init({0.0f, 0.0f, 0.0f}, "TreeWeaponEquipTransOffset", "", obj);
    mTreeWeaponEquipRotOffset.init({0.0f, 0.0f, 0.0f}, "TreeWeaponEquipRotOffset", "", obj);
    mWetRatioToDie.init(0.5f, "WetRatioToDie", "", obj);
    mEnvWetRatioToDie.init(0.95f, "EnvWetRatioToDie", "", obj);
    mNPCTurnAngleDiff.init(30.0f, "NPCTurnAngleDiff", "", obj);
    mNPCWaitFrameAfterEvent.init(60, "NPCWaitFrameAfterEvent", "", obj);
    mNPCIgnorePlayerTime.init(10.0f, "NPCIgnorePlayerTime", "", obj);
    mNPCCancelIgnorePlayerTime.init(1800.0f, "NPCCancelIgnorePlayerTime", "", obj);
    mNPCOpenDoorDistance.init(5.0f, "NPCOpenDoorDistance", "", obj);
    mNPCWalkRateOnSandAndSnow.init(0.8f, "NPCWalkRateOnSandAndSnow", "", obj);
    mNPCDownVerticallyAngle.init(20.0f, "NPCDownVerticallyAngle", "", obj);
    mGerudoQueenSafetyAreaRadius.init(12.0f, "GerudoQueenSafetyAreaRadius", "", obj);
    mCreateFairyLimitCount.init(10, "CreateFairyLimitCount", "", obj);
    mTerrorRegistSpeed.init(190.0f, "TerrorRegistSpeed", "", obj);
    mTerrorUnregistSpeed.init(60.0f, "TerrorUnregistSpeed", "", obj);
    mTerrorRegistTimer.init(30, "TerrorRegistTimer", "", obj);
    mTerrorRadiusOffset.init(1.5f, "TerrorRadiusOffset", "", obj);
    mSpeedTerrorLevel.init(2, "SpeedTerrorLevel", "", obj);
    mSpeedTerrorLevelHuge.init(4, "SpeedTerrorLevelHuge", "", obj);
    mSpeedTerrorLevelCheckRadius.init(3.0f, "SpeedTerrorLevelCheckRadius", "", obj);
    mAtDirTypeAffectRatio.init(1.0f, "AtDirTypeAffectRatio", "", obj);
    mRainyAwnHearingLevel.init(0.7f, "RainyAwnHearingLevel", "", obj);
    mHorseBindOffsetYOfMaleUMii.init(0.0f, "HorseBindOffsetYOfMaleUMii", "", obj);
    mHorseBindOffsetYOfFemaleUMii.init(0.0f, "HorseBindOffsetYOfFemaleUMii", "", obj);
    mHorseFamiliarityIncreasePerFrame.init({0.0f, 0.0f, 0.0f}, "HorseFamiliarityIncreasePerFrame",
                                           "", obj);
    mHorseFamiliarityIncreaseSootheAtFirstRun.init(
        {0.3f, 0.08f, 0.06f}, "HorseFamiliarityIncreaseSootheAtFirstRun", "", obj);
    mHorseFamiliarityIncreaseSootheAfterRun.init({0.3f, 0.08f, 0.06f},
                                                 "HorseFamiliarityIncreaseSootheAfterRun", "", obj);
    mHorseFamiliarityIncreaseSootheAfterGearTop.init(
        {0.3f, 0.08f, 0.06f}, "HorseFamiliarityIncreaseSootheAfterGearTop", "", obj);
    mHorseFamiliarityIncreaseSootheAfterJump.init(
        {0.3f, 0.08f, 0.06f}, "HorseFamiliarityIncreaseSootheAfterJump", "", obj);
    mHorseFamiliarityIncreaseSootheWhileResisting.init(
        {0.3f, 0.08f, 0.06f}, "HorseFamiliarityIncreaseSootheWhileResisting", "", obj);
    mHorseFamiliarityIncreaseEat.init({0.7f, 0.2f, 0.1f}, "HorseFamiliarityIncreaseEat", "", obj);
    mHorseAlertProbability.init({0.001f, 0.003f, 0.001f}, "HorseAlertProbability", "", obj);
    mHorseAlertFramesMin.init({120.0f, 120.0f, 120.0f}, "HorseAlertFramesMin", "", obj);
    mHorseAlertFramesMax.init({240.0f, 240.0f, 240.0f}, "HorseAlertFramesMax", "", obj);
    mHorseExtraChargeNum.init(3, "HorseExtraChargeNum", "", obj);
    mPlayerGrabThrowDiffRate.init(0.2f, "PlayerGrabThrowDiffRate", "", obj);
}

} // namespace ksys::res
