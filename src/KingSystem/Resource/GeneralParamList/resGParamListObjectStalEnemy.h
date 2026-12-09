// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectStalEnemy : public GParamListObject {
  public:
    GParamListObjectStalEnemy() {
        auto* const obj = &mObj;

        mHeadActorName.init("", "HeadActorName", "", obj);
        mLeftArmActorName.init("", "LeftArmActorName", "", obj);
    }

    agl::utl::Parameter<sead::SafeString> mHeadActorName;
    agl::utl::Parameter<sead::SafeString> mLeftArmActorName;
};
BOTW_CHECK_SIZE(GParamListObjectStalEnemy, 0x48);

} // namespace ksys::res
