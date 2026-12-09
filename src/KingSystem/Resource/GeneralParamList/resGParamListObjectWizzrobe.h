// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectWizzrobe : public GParamListObject {
  public:
    GParamListObjectWizzrobe();

    agl::utl::Parameter<s32> mMagicWeatherType;
    agl::utl::Parameter<sead::SafeString> mMagicFallActorName;
    agl::utl::Parameter<f32> mMagicFallIgniteRotSpd;
    agl::utl::Parameter<f32> mMagicFallOffsetY;
    agl::utl::Parameter<f32> mMagicFallCenterOffsetXZ;
    agl::utl::Parameter<f32> mMagicFallRandRadius;
    agl::utl::Parameter<f32> mMagicFallIntervalMax;
    agl::utl::Parameter<f32> mMagicFallIntervalMin;
    agl::utl::Parameter<sead::SafeString> mSummonActorName;
};
BOTW_CHECK_SIZE(GParamListObjectWizzrobe, 0xb8);

inline GParamListObjectWizzrobe::GParamListObjectWizzrobe() {
    auto* const obj = &mObj;

    mMagicWeatherType.init(0, "MagicWeatherType", "", obj);
    mMagicFallActorName.init("", "MagicFallActorName", "", obj);
    mMagicFallIgniteRotSpd.init(0.0f, "MagicFallIgniteRotSpd", "", obj);
    mMagicFallOffsetY.init(6.0f, "MagicFallOffsetY", "", obj);
    mMagicFallCenterOffsetXZ.init(5.0f, "MagicFallCenterOffsetXZ", "", obj);
    mMagicFallRandRadius.init(12.0f, "MagicFallRandRadius", "", obj);
    mMagicFallIntervalMax.init(20.0f, "MagicFallIntervalMax", "", obj);
    mMagicFallIntervalMin.init(15.0f, "MagicFallIntervalMin", "", obj);
    mSummonActorName.init("", "SummonActorName", "", obj);
}

} // namespace ksys::res
