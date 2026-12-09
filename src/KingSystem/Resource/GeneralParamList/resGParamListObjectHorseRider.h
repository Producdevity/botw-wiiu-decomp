// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectHorseRider : public GParamListObject {
  public:
    GParamListObjectHorseRider();

    agl::utl::Parameter<sead::SafeString> mRootNode;
    agl::utl::Parameter<sead::SafeString> mSpineNode;
    agl::utl::Parameter<sead::SafeString> mRotBaseNode;
    agl::utl::Parameter<sead::Vector3f> mRotAxis;
    agl::utl::Parameter<f32> mRotLimit;
    agl::utl::Parameter<sead::Vector3f> mWeaponTransOffsetSmallSword;
    agl::utl::Parameter<sead::Vector3f> mWeaponTransOffsetLargeSword;
    agl::utl::Parameter<sead::Vector3f> mWeaponTransOffsetSpear;
    agl::utl::Parameter<sead::Vector3f> mWeaponTransOffsetBow;
    agl::utl::Parameter<sead::Vector3f> mWeaponTransOffsetShield;
    agl::utl::Parameter<sead::SafeString> mLeftFootNode;
    agl::utl::Parameter<sead::Vector3f> mLeftFootRotAxis;
    agl::utl::Parameter<sead::SafeString> mRightFootNode;
    agl::utl::Parameter<sead::Vector3f> mRightFootRotAxis;
    agl::utl::Parameter<f32> mFootRotRatio;
    agl::utl::Parameter<f32> mFootRetRotRatio;
    agl::utl::Parameter<f32> mFootRotAngleForKuma;
};
BOTW_CHECK_SIZE(GParamListObjectHorseRider, 0x184);

inline GParamListObjectHorseRider::GParamListObjectHorseRider() {
    auto* const obj = &mObj;

    mRootNode.init("", "RootNode", "", obj);
    mSpineNode.init("", "SpineNode", "", obj);
    mRotBaseNode.init("", "RotBaseNode", "", obj);
    mRotAxis.init({0.0f, 1.0f, 0.0f}, "RotAxis", "", obj);
    mRotLimit.init(0.0f, "RotLimit", "", obj);
    mWeaponTransOffsetSmallSword.init({0.0f, 0.0f, 0.0f}, "WeaponTransOffsetSmallSword", "", obj);
    mWeaponTransOffsetLargeSword.init({0.0f, 0.0f, 0.0f}, "WeaponTransOffsetLargeSword", "", obj);
    mWeaponTransOffsetSpear.init({0.0f, 0.0f, 0.0f}, "WeaponTransOffsetSpear", "", obj);
    mWeaponTransOffsetBow.init({0.0f, 0.0f, 0.0f}, "WeaponTransOffsetBow", "", obj);
    mWeaponTransOffsetShield.init({0.0f, 0.0f, 0.0f}, "WeaponTransOffsetShield", "", obj);
    mLeftFootNode.init("", "LeftFootNode", "", obj);
    mLeftFootRotAxis.init({0.0f, 0.0f, 0.0f}, "LeftFootRotAxis", "", obj);
    mRightFootNode.init("", "RightFootNode", "", obj);
    mRightFootRotAxis.init({0.0f, 0.0f, 0.0f}, "RightFootRotAxis", "", obj);
    mFootRotRatio.init(0.4f, "FootRotRatio", "", obj);
    mFootRetRotRatio.init(0.8f, "FootRetRotRatio", "", obj);
    mFootRotAngleForKuma.init(0.0f, "FootRotAngleForKuma", "", obj);
}

} // namespace ksys::res
