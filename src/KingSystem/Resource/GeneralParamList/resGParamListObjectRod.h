// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectRod : public GParamListObject {
  public:
    GParamListObjectRod();

    agl::utl::Parameter<sead::SafeString> mMagicName;
    agl::utl::Parameter<s32> mChargeMagicNum;
    agl::utl::Parameter<s32> mChargeMagicInterval;
    agl::utl::Parameter<s32> mMagicPower;
    agl::utl::Parameter<f32> mMagicSpeed;
    agl::utl::Parameter<f32> mMagicSpeedByThrow;
    agl::utl::Parameter<f32> mMagicGravity;
    agl::utl::Parameter<f32> mMagicRadius;
    agl::utl::Parameter<s32> mScaleTime;
    agl::utl::Parameter<f32> mMagicRange;
    agl::utl::Parameter<f32> mMagicSpeedByEnemy;
    agl::utl::Parameter<f32> mMagicGravityByEnemy;
    agl::utl::Parameter<f32> mMagicRadiusByEnemy;
    agl::utl::Parameter<s32> mScaleTimeByEnemy;
    agl::utl::Parameter<f32> mMagicRangeByEnemy;
};
BOTW_CHECK_SIZE(GParamListObjectRod, 0x114);

inline GParamListObjectRod::GParamListObjectRod() {
    auto* const obj = &mObj;

    mMagicName.init("", "MagicName", "", obj);
    mChargeMagicNum.init(4, "ChargeMagicNum", "", obj);
    mChargeMagicInterval.init(5, "ChargeMagicInterval", "", obj);
    mMagicPower.init(0, "MagicPower", "", obj);
    mMagicSpeed.init(0.0f, "MagicSpeed", "", obj);
    mMagicSpeedByThrow.init(0.0f, "MagicSpeedByThrow", "", obj);
    mMagicGravity.init(0.5f, "MagicGravity", "", obj);
    mMagicRadius.init(1.0f, "MagicRadius", "", obj);
    mScaleTime.init(1, "ScaleTime", "", obj);
    mMagicRange.init(1.0f, "MagicRange", "", obj);
    mMagicSpeedByEnemy.init(0.0f, "MagicSpeedByEnemy", "", obj);
    mMagicGravityByEnemy.init(0.5f, "MagicGravityByEnemy", "", obj);
    mMagicRadiusByEnemy.init(1.0f, "MagicRadiusByEnemy", "", obj);
    mScaleTimeByEnemy.init(1, "ScaleTimeByEnemy", "", obj);
    mMagicRangeByEnemy.init(1.0f, "MagicRangeByEnemy", "", obj);
}

} // namespace ksys::res
