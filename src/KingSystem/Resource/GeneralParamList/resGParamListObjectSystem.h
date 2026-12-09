// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectSystem : public GParamListObject {
  public:
    GParamListObjectSystem();

    agl::utl::Parameter<sead::SafeString> mSameGroupActorName;
    agl::utl::Parameter<bool> mIsGetItemSelf;
};
BOTW_CHECK_SIZE(GParamListObjectSystem, 0x44);

inline GParamListObjectSystem::GParamListObjectSystem() {
    auto* const obj = &mObj;

    mSameGroupActorName.init("", "SameGroupActorName", "", obj);
    mIsGetItemSelf.init(false, "IsGetItemSelf", "", obj);
}

} // namespace ksys::res
