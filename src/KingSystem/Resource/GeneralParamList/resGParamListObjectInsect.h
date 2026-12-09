// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectInsect : public GParamListObject {
  public:
    GParamListObjectInsect();

    agl::utl::Parameter<s32> mFireResistanceLevel;
};
BOTW_CHECK_SIZE(GParamListObjectInsect, 0x30);

inline GParamListObjectInsect::GParamListObjectInsect() {
    auto* const obj = &mObj;

    mFireResistanceLevel.init(0, "FireResistanceLevel", "", obj);
}

} // namespace ksys::res
