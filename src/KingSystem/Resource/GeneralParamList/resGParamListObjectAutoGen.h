// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectAutoGen : public GParamListObject {
  public:
    GParamListObjectAutoGen();

    agl::utl::Parameter<sead::SafeString> mSetName;
    agl::utl::Parameter<sead::SafeString> mKeyActorName;
    agl::utl::Parameter<f32> mSetRadius;
};
BOTW_CHECK_SIZE(GParamListObjectAutoGen, 0x58);

inline GParamListObjectAutoGen::GParamListObjectAutoGen() {
    auto* const obj = &mObj;

    mSetName.init("", "SetName", "", obj);
    mKeyActorName.init("", "KeyActorName", "", obj);
    mSetRadius.init(0.0f, "SetRadius", "", obj);
}

} // namespace ksys::res
