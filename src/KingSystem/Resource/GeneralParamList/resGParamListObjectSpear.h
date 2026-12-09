// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectSpear : public GParamListObject {
  public:
    GParamListObjectSpear();

    agl::utl::Parameter<sead::SafeString> mPodName;
    agl::utl::Parameter<sead::Vector3f> mPlayerHoldTransOffset;
    agl::utl::Parameter<sead::Vector3f> mPlayerHoldRotOffset;
    agl::utl::Parameter<sead::Vector3f> mPlayerEquipTransOffset;
    agl::utl::Parameter<sead::Vector3f> mPlayerEquipRotOffset;
    agl::utl::Parameter<sead::Vector3f> mRideHorsePlayerHoldTransOffset;
    agl::utl::Parameter<sead::Vector3f> mRideHorsePlayerHoldRotOffset;
    agl::utl::Parameter<sead::Vector3f> mAffectTransOffsetShield;
    agl::utl::Parameter<sead::Vector3f> mAffectRotOffsetShield;
    agl::utl::Parameter<sead::Vector3f> mAffectTransOffsetBow;
    agl::utl::Parameter<sead::Vector3f> mAffectRotOffsetBow;
    agl::utl::Parameter<sead::Vector3f> mGrabPlayerHoldTransOffset;
    agl::utl::Parameter<sead::Vector3f> mGrabPlayerHoldRotOffset;
    agl::utl::Parameter<sead::Vector3f> mGrabAffectTransOffsetShield;
    agl::utl::Parameter<sead::Vector3f> mGrabAffectRotOffsetShield;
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
    agl::utl::Parameter<sead::SafeString> mWeaponSubType;
};
BOTW_CHECK_SIZE(GParamListObjectSpear, 0x288);

inline GParamListObjectSpear::GParamListObjectSpear() {
    auto* const obj = &mObj;

    mPodName.init("", "PodName", "", obj);
    mPlayerHoldTransOffset.init({-0.9f, -0.02f, 0.52f}, "PlayerHoldTransOffset", "", obj);
    mPlayerHoldRotOffset.init({0.0f, -120.0f, -180.0f}, "PlayerHoldRotOffset", "", obj);
    mPlayerEquipTransOffset.init({0.0f, 0.0f, 0.0f}, "PlayerEquipTransOffset", "", obj);
    mPlayerEquipRotOffset.init({0.0f, 0.0f, 0.0f}, "PlayerEquipRotOffset", "", obj);
    mRideHorsePlayerHoldTransOffset.init({0.0f, 0.0f, 0.0f}, "RideHorsePlayerHoldTransOffset", "",
                                         obj);
    mRideHorsePlayerHoldRotOffset.init({0.0f, 0.0f, 0.0f}, "RideHorsePlayerHoldRotOffset", "", obj);
    mAffectTransOffsetShield.init({0.0f, 0.0f, 0.0f}, "AffectTransOffsetShield", "", obj);
    mAffectRotOffsetShield.init({0.0f, 0.0f, 0.0f}, "AffectRotOffsetShield", "", obj);
    mAffectTransOffsetBow.init({0.0f, 0.0f, 0.0f}, "AffectTransOffsetBow", "", obj);
    mAffectRotOffsetBow.init({0.0f, 0.0f, 0.0f}, "AffectRotOffsetBow", "", obj);
    mGrabPlayerHoldTransOffset.init({-0.87f, -0.17f, -0.34f}, "GrabPlayerHoldTransOffset", "", obj);
    mGrabPlayerHoldRotOffset.init({-60.0f, -20.0f, -90.0f}, "GrabPlayerHoldRotOffset", "", obj);
    mGrabAffectTransOffsetShield.init({0.0f, -0.03f, 0.0f}, "GrabAffectTransOffsetShield", "", obj);
    mGrabAffectRotOffsetShield.init({-5.0f, 0.0f, 0.0f}, "GrabAffectRotOffsetShield", "", obj);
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
    mWeaponSubType.init("", "WeaponSubType", "", obj);
}

} // namespace ksys::res
