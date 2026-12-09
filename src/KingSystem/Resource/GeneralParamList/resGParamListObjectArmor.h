// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectArmor : public GParamListObject {
  public:
    GParamListObjectArmor();

    agl::utl::Parameter<s32> mStarNum;
    agl::utl::Parameter<s32> mDefenceAddLevel;
    agl::utl::Parameter<sead::SafeString> mWindScaleMesh;
    agl::utl::Parameter<f32> mWindScale;
    agl::utl::Parameter<sead::SafeString> mNextRankName;
    agl::utl::Parameter<sead::Vector3f> mAffectTransOffsetShield;
    agl::utl::Parameter<sead::Vector3f> mAffectRotOffsetShield;
};
BOTW_CHECK_SIZE(GParamListObjectArmor, 0xa8);

inline GParamListObjectArmor::GParamListObjectArmor() {
    auto* const obj = &mObj;

    mStarNum.init(0, "StarNum", "", obj);
    mDefenceAddLevel.init(0, "DefenceAddLevel", "", obj);
    mWindScaleMesh.init("", "WindScaleMesh", "", obj);
    mWindScale.init(0.0f, "WindScale", "", obj);
    mNextRankName.init("", "NextRankName", "", obj);
    mAffectTransOffsetShield.init({0.0f, 0.0f, 0.0f}, "AffectTransOffsetShield", "", obj);
    mAffectRotOffsetShield.init({0.0f, 0.0f, 0.0f}, "AffectRotOffsetShield", "", obj);
}

} // namespace ksys::res
