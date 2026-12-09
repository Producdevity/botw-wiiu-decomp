// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectMonsterShop : public GParamListObject {
  public:
    GParamListObjectMonsterShop();

    agl::utl::Parameter<s32> mBuyMamo;
    agl::utl::Parameter<s32> mSellMamo;
};
BOTW_CHECK_SIZE(GParamListObjectMonsterShop, 0x40);

inline GParamListObjectMonsterShop::GParamListObjectMonsterShop() {
    auto* const obj = &mObj;

    mBuyMamo.init(0, "BuyMamo", "", obj);
    mSellMamo.init(0, "SellMamo", "", obj);
}

} // namespace ksys::res
