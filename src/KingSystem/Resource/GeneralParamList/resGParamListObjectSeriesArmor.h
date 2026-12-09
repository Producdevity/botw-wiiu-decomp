// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectSeriesArmor : public GParamListObject {
  public:
    GParamListObjectSeriesArmor();

    agl::utl::Parameter<sead::SafeString> mSeriesType;
    agl::utl::Parameter<bool> mEnableCompBonus;
};
BOTW_CHECK_SIZE(GParamListObjectSeriesArmor, 0x44);

inline GParamListObjectSeriesArmor::GParamListObjectSeriesArmor() {
    auto* const obj = &mObj;

    mSeriesType.init("", "SeriesType", "", obj);
    mEnableCompBonus.init(false, "EnableCompBonus", "", obj);
}

} // namespace ksys::res
