// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectGeneral : public GParamListObject {
  public:
    GParamListObjectGeneral();

    agl::utl::Parameter<f32> mSpeed;
    agl::utl::Parameter<s32> mLife;
    agl::utl::Parameter<bool> mIsLifeInfinite;
    agl::utl::Parameter<f32> mElectricalDischarge;
    agl::utl::Parameter<bool> mIsBurnOutBorn;
    agl::utl::Parameter<sead::SafeString> mBurnOutBornName;
    agl::utl::Parameter<bool> mIsBurnOutBornIdent;
    agl::utl::Parameter<sead::SafeString> mChangeDropTableName;
};
BOTW_CHECK_SIZE(GParamListObjectGeneral, 0xa8);

inline GParamListObjectGeneral::GParamListObjectGeneral() {
    auto* const obj = &mObj;

    mSpeed.init(1.0f, "Speed", "", obj);
    mLife.init(100, "Life", "", obj);
    mIsLifeInfinite.init(false, "IsLifeInfinite", "", obj);
    mElectricalDischarge.init(1.0f, "ElectricalDischarge", "", obj);
    mIsBurnOutBorn.init(false, "IsBurnOutBorn", "", obj);
    mBurnOutBornName.init("", "BurnOutBornName", "", obj);
    mIsBurnOutBornIdent.init(false, "IsBurnOutBornIdent", "", obj);
    mChangeDropTableName.init("", "ChangeDropTableName", "", obj);
}

} // namespace ksys::res
