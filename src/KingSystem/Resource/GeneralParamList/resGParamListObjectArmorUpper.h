// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectArmorUpper : public GParamListObject {
  public:
    GParamListObjectArmorUpper();

    agl::utl::Parameter<bool> mIsDispOffPorch;
    agl::utl::Parameter<sead::Vector3f> mShiekerStoneTransOffset;
    agl::utl::Parameter<sead::Vector3f> mShiekerStoneRotOffset;
    agl::utl::Parameter<bool> mDisableSelfMantle;
    agl::utl::Parameter<s32> mUseMantleType;
};
BOTW_CHECK_SIZE(GParamListObjectArmorUpper, 0x80);

inline GParamListObjectArmorUpper::GParamListObjectArmorUpper() {
    auto* const obj = &mObj;

    mIsDispOffPorch.init(false, "IsDispOffPorch", "", obj);
    mShiekerStoneTransOffset.init({0.0f, 0.0f, 0.0f}, "ShiekerStoneTransOffset", "", obj);
    mShiekerStoneRotOffset.init({0.0f, 0.0f, 0.0f}, "ShiekerStoneRotOffset", "", obj);
    mDisableSelfMantle.init(false, "DisableSelfMantle", "", obj);
    mUseMantleType.init(0, "UseMantleType", "", obj);
}

} // namespace ksys::res
