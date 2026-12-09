// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectAnimalFollowOffset : public GParamListObject {
  public:
    GParamListObjectAnimalFollowOffset();

    agl::utl::Parameter<sead::Vector3f> mEatLocalOffset;
};
BOTW_CHECK_SIZE(GParamListObjectAnimalFollowOffset, 0x38);

inline GParamListObjectAnimalFollowOffset::GParamListObjectAnimalFollowOffset() {
    auto* const obj = &mObj;

    mEatLocalOffset.init({0.0f, 0.0f, 0.0f}, "EatLocalOffset", "", obj);
}

} // namespace ksys::res
