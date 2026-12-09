// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectCureItem : public GParamListObject {
  public:
    GParamListObjectCureItem();

    agl::utl::Parameter<s32> mHitPointRecover;
    agl::utl::Parameter<sead::SafeString> mEffectType;
    agl::utl::Parameter<s32> mEffectLevel;
    agl::utl::Parameter<s32> mEffectiveTime;
};
BOTW_CHECK_SIZE(GParamListObjectCureItem, 0x64);

inline GParamListObjectCureItem::GParamListObjectCureItem() {
    auto* const obj = &mObj;

    mHitPointRecover.init(0, "HitPointRecover", "", obj);
    mEffectType.init("None", "EffectType", "", obj);
    mEffectLevel.init(0, "EffectLevel", "", obj);
    mEffectiveTime.init(0, "EffectiveTime", "", obj);
}

} // namespace ksys::res
