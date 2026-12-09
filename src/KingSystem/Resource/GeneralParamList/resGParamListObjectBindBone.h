// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectBindBone : public GParamListObject {
  public:
    GParamListObjectBindBone();

    agl::utl::Parameter<sead::SafeString> mBoneName;
    agl::utl::Parameter<sead::Vector3f> mBoneOffset;
    agl::utl::Parameter<sead::Vector3f> mBoneRotate;
};
BOTW_CHECK_SIZE(GParamListObjectBindBone, 0x64);

inline GParamListObjectBindBone::GParamListObjectBindBone() {
    auto* const obj = &mObj;

    mBoneName.init("", "BoneName", "", obj);
    mBoneOffset.init({0.0f, 0.0f, 0.0f}, "BoneOffset", "", obj);
    mBoneRotate.init({0.0f, 0.0f, 0.0f}, "BoneRotate", "", obj);
}

} // namespace ksys::res
