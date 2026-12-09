// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectBindActor : public GParamListObject {
  public:
    GParamListObjectBindActor();

    agl::utl::Parameter<sead::SafeString> mBindActorName;
    agl::utl::Parameter<bool> mIsKeepSleep;
};

inline GParamListObjectBindActor::GParamListObjectBindActor() {
    auto* const obj = &mObj;

    mBindActorName.init("", "BindActorName", "", obj);
    mIsKeepSleep.init(false, "IsKeepSleep", "", obj);
}

} // namespace ksys::res
