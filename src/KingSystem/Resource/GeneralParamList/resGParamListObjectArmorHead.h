// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectArmorHead : public GParamListObject {
  public:
    GParamListObjectArmorHead();

    agl::utl::Parameter<sead::Vector3f> mEarRotate;
    agl::utl::Parameter<s32> mMantleType;
    agl::utl::Parameter<sead::SafeString> mMaskType;
};
BOTW_CHECK_SIZE(GParamListObjectArmorHead, 0x5c);

inline GParamListObjectArmorHead::GParamListObjectArmorHead() {
    auto* const obj = &mObj;

    mEarRotate.init({0.0f, 0.0f, 0.0f}, "EarRotate", "", obj);
    mMantleType.init(0, "MantleType", "", obj);
    mMaskType.init("", "MaskType", "", obj);
}

} // namespace ksys::res
