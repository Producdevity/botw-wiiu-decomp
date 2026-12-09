// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectBeam : public GParamListObject {
  public:
    GParamListObjectBeam();

    agl::utl::Parameter<s32> mBeamLevel;
};
BOTW_CHECK_SIZE(GParamListObjectBeam, 0x30);

inline GParamListObjectBeam::GParamListObjectBeam() {
    auto* const obj = &mObj;

    mBeamLevel.init(511, "BeamLevel", "", obj);
}

} // namespace ksys::res
