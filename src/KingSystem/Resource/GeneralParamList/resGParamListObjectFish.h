// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectFish : public GParamListObject {
  public:
    GParamListObjectFish();

    agl::utl::Parameter<f32> mRestoreSpeedRate;
    agl::utl::Parameter<f32> mRestoreSpeedRateAdd;
    agl::utl::Parameter<f32> mLimitAngle;
    agl::utl::Parameter<f32> mLimitAngleAdd;
    agl::utl::Parameter<f32> mPrevSpeedRate;
};
BOTW_CHECK_SIZE(GParamListObjectFish, 0x70);

inline GParamListObjectFish::GParamListObjectFish() {
    auto* const obj = &mObj;

    mRestoreSpeedRate.init(0.3f, "RestoreSpeedRate", "", obj);
    mRestoreSpeedRateAdd.init(-0.05f, "RestoreSpeedRateAdd", "", obj);
    mLimitAngle.init(60.0f, "LimitAngle", "", obj);
    mLimitAngleAdd.init(10.0f, "LimitAngleAdd", "", obj);
    mPrevSpeedRate.init(0.3f, "PrevSpeedRate", "", obj);
}

} // namespace ksys::res
