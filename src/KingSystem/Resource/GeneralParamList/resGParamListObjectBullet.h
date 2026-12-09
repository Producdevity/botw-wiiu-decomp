// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectBullet : public GParamListObject {
  public:
    GParamListObjectBullet();

    agl::utl::Parameter<bool> mNoHitParent;
    agl::utl::Parameter<bool> mIsLimitCount;
};
BOTW_CHECK_SIZE(GParamListObjectBullet, 0x40);

inline GParamListObjectBullet::GParamListObjectBullet() {
    auto* const obj = &mObj;

    mNoHitParent.init(true, "NoHitParent", "", obj);
    mIsLimitCount.init(false, "IsLimitCount", "", obj);
}

} // namespace ksys::res
