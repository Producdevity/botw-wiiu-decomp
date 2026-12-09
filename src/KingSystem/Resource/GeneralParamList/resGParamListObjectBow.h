// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectBow : public GParamListObject {
  public:
    GParamListObjectBow();

    agl::utl::Parameter<sead::SafeString> mQuiverName;
    agl::utl::Parameter<sead::SafeString> mArrowName;
    agl::utl::Parameter<bool> mIsGuardPierce;
    agl::utl::Parameter<f32> mExtraDamageRatio;
    agl::utl::Parameter<f32> mBaseAttackPowerRatio;
    agl::utl::Parameter<bool> mIsLeadShot;
    agl::utl::Parameter<s32> mLeadShotNum;
    agl::utl::Parameter<f32> mLeadShotAng;
    agl::utl::Parameter<s32> mLeadShotInterval;
    agl::utl::Parameter<bool> mIsRapidFire;
    agl::utl::Parameter<s32> mRapidFireNum;
    agl::utl::Parameter<s32> mRapidFireInterval;
    agl::utl::Parameter<bool> mIsLongRange;
    agl::utl::Parameter<f32> mArrowFirstSpeed;
    agl::utl::Parameter<f32> mArrowAcceleration;
    agl::utl::Parameter<f32> mArrowStabilitySpeed;
    agl::utl::Parameter<f32> mArrowFallAcceleration;
    agl::utl::Parameter<f32> mArrowFallStabilitySpeed;
    agl::utl::Parameter<f32> mArrowGravity;
    agl::utl::Parameter<sead::Vector3f> mPlayerHoldTransOffset;
    agl::utl::Parameter<sead::Vector3f> mPlayerHoldRotOffset;
    agl::utl::Parameter<sead::Vector3f> mPlayerEquipTransOffset;
    agl::utl::Parameter<sead::Vector3f> mPlayerEquipRotOffset;
    agl::utl::Parameter<sead::Vector3f> mSquatPlayerHoldTransAddOffset;
    agl::utl::Parameter<sead::Vector3f> mSquatPlayerHoldRotAddOffset;
    agl::utl::Parameter<sead::Vector3f> mNPCHoldTransOffset;
    agl::utl::Parameter<sead::Vector3f> mNPCHoldRotOffset;
    agl::utl::Parameter<sead::Vector3f> mNPCEquipTransOffset;
    agl::utl::Parameter<sead::Vector3f> mNPCEquipRotOffset;
    agl::utl::Parameter<sead::Vector3f> mEnemyEquipTransOffset;
    agl::utl::Parameter<sead::Vector3f> mEnemyEquipRotOffset;
    agl::utl::Parameter<sead::Vector3f> mStandEquipTransOffset;
    agl::utl::Parameter<sead::Vector3f> mStandEquipRotOffset;
    agl::utl::Parameter<f32> mArrowChargeRate;
    agl::utl::Parameter<f32> mArrowReloadRate;
    agl::utl::Parameter<sead::SafeString> mWeaponSubType;
};
BOTW_CHECK_SIZE(GParamListObjectBow, 0x2dc);

inline GParamListObjectBow::GParamListObjectBow() {
    auto* const obj = &mObj;

    mQuiverName.init("", "QuiverName", "", obj);
    mArrowName.init("", "ArrowName", "", obj);
    mIsGuardPierce.init(false, "IsGuardPierce", "", obj);
    mExtraDamageRatio.init(1.0f, "ExtraDamageRatio", "", obj);
    mBaseAttackPowerRatio.init(1.0f, "BaseAttackPowerRatio", "", obj);
    mIsLeadShot.init(false, "IsLeadShot", "", obj);
    mLeadShotNum.init(0, "LeadShotNum", "", obj);
    mLeadShotAng.init(45.0f, "LeadShotAng", "", obj);
    mLeadShotInterval.init(0, "LeadShotInterval", "", obj);
    mIsRapidFire.init(false, "IsRapidFire", "", obj);
    mRapidFireNum.init(0, "RapidFireNum", "", obj);
    mRapidFireInterval.init(0, "RapidFireInterval", "", obj);
    mIsLongRange.init(false, "IsLongRange", "", obj);
    mArrowFirstSpeed.init(4.5f, "ArrowFirstSpeed", "", obj);
    mArrowAcceleration.init(-0.1f, "ArrowAcceleration", "", obj);
    mArrowStabilitySpeed.init(3.0f, "ArrowStabilitySpeed", "", obj);
    mArrowFallAcceleration.init(-0.2f, "ArrowFallAcceleration", "", obj);
    mArrowFallStabilitySpeed.init(1.0f, "ArrowFallStabilitySpeed", "", obj);
    mArrowGravity.init(-9.8f, "ArrowGravity", "", obj);
    mPlayerHoldTransOffset.init({-0.2f, -0.01f, 0.0f}, "PlayerHoldTransOffset", "", obj);
    mPlayerHoldRotOffset.init({12.0f, -60.0f, -22.0f}, "PlayerHoldRotOffset", "", obj);
    mPlayerEquipTransOffset.init({0.0f, 0.0f, 0.0f}, "PlayerEquipTransOffset", "", obj);
    mPlayerEquipRotOffset.init({0.0f, 0.0f, 0.0f}, "PlayerEquipRotOffset", "", obj);
    mSquatPlayerHoldTransAddOffset.init({0.0f, 0.0f, 0.0f}, "SquatPlayerHoldTransAddOffset", "",
                                        obj);
    mSquatPlayerHoldRotAddOffset.init({0.0f, 0.0f, 0.0f}, "SquatPlayerHoldRotAddOffset", "", obj);
    mNPCHoldTransOffset.init({0.0f, 0.0f, 0.0f}, "NPCHoldTransOffset", "", obj);
    mNPCHoldRotOffset.init({0.0f, 0.0f, 0.0f}, "NPCHoldRotOffset", "", obj);
    mNPCEquipTransOffset.init({0.0f, 0.0f, 0.0f}, "NPCEquipTransOffset", "", obj);
    mNPCEquipRotOffset.init({0.0f, 0.0f, 0.0f}, "NPCEquipRotOffset", "", obj);
    mEnemyEquipTransOffset.init({0.0f, 0.0f, 0.0f}, "EnemyEquipTransOffset", "", obj);
    mEnemyEquipRotOffset.init({0.0f, 0.0f, 0.0f}, "EnemyEquipRotOffset", "", obj);
    mStandEquipTransOffset.init({0.0f, 0.0f, 0.0f}, "StandEquipTransOffset", "", obj);
    mStandEquipRotOffset.init({0.0f, 0.0f, 0.0f}, "StandEquipRotOffset", "", obj);
    mArrowChargeRate.init(1.0f, "ArrowChargeRate", "", obj);
    mArrowReloadRate.init(1.0f, "ArrowReloadRate", "", obj);
    mWeaponSubType.init("", "WeaponSubType", "", obj);
}

} // namespace ksys::res
