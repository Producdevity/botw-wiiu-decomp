// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectSwarm : public GParamListObject {
  public:
    GParamListObjectSwarm();

    agl::utl::Parameter<s32> mSwarmSubActorNum;
    agl::utl::Parameter<s32> mSwarmPattern;
    agl::utl::Parameter<sead::SafeString> mDeadActorName;
};
BOTW_CHECK_SIZE(GParamListObjectSwarm, 0x54);

inline GParamListObjectSwarm::GParamListObjectSwarm() {
    auto* const obj = &mObj;

    mSwarmSubActorNum.init(50, "SwarmSubActorNum", "", obj);
    mSwarmPattern.init(0, "SwarmPattern", "", obj);
    mDeadActorName.init("", "DeadActorName", "", obj);
}

} // namespace ksys::res
