// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectHorseCreator : public GParamListObject {
  public:
    GParamListObjectHorseCreator() {
        auto* const obj = &mObj;

        mHorseNames.init("", "HorseNames", "", obj);
        mLeaderHorseNames.init("", "LeaderHorseNames", "", obj);
    }

    agl::utl::Parameter<sead::SafeString> mHorseNames;
    agl::utl::Parameter<sead::SafeString> mLeaderHorseNames;
};
BOTW_CHECK_SIZE(GParamListObjectHorseCreator, 0x48);

} // namespace ksys::res
