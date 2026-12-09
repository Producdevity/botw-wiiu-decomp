// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectEatTarget : public GParamListObject {
  public:
    GParamListObjectEatTarget();

    agl::utl::Parameter<sead::SafeString> mFavoriteEatActorNames;
    agl::utl::Parameter<sead::SafeString> mFavoriteEatActorTags;
    agl::utl::Parameter<sead::SafeString> mEatActorNames;
    agl::utl::Parameter<sead::SafeString> mEatActorNames2;
    agl::utl::Parameter<sead::SafeString> mEatActorNames3;
    agl::utl::Parameter<sead::SafeString> mEatActorTags;
};
BOTW_CHECK_SIZE(GParamListObjectEatTarget, 0x98);

inline GParamListObjectEatTarget::GParamListObjectEatTarget() {
    auto* const obj = &mObj;

    mFavoriteEatActorNames.init("", "FavoriteEatActorNames", "", obj);
    mFavoriteEatActorTags.init("", "FavoriteEatActorTags", "", obj);
    mEatActorNames.init("", "EatActorNames", "", obj);
    mEatActorNames2.init("", "EatActorNames2", "", obj);
    mEatActorNames3.init("", "EatActorNames3", "", obj);
    mEatActorTags.init("", "EatActorTags", "", obj);
}

} // namespace ksys::res
