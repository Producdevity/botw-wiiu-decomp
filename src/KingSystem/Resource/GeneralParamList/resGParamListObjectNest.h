// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectNest : public GParamListObject {
  public:
    GParamListObjectNest();

    agl::utl::Parameter<sead::SafeString> mCreateActor;
};
BOTW_CHECK_SIZE(GParamListObjectNest, 0x34);

inline GParamListObjectNest::GParamListObjectNest() {
    auto* const obj = &mObj;

    mCreateActor.init("", "CreateActor", "", obj);
}

} // namespace ksys::res
