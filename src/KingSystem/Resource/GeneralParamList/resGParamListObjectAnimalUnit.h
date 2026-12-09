// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectAnimalUnit : public GParamListObject {
  public:
    GParamListObjectAnimalUnit();

    agl::utl::Parameter<sead::SafeString> mSpeedActorName;
    agl::utl::Parameter<f32> mBasePlayRate;
    agl::utl::Parameter<s32> mGearMaxNum;
    agl::utl::Parameter<bool> mIsSetWaitASAtGear0;
    agl::utl::Parameter<f32> mStressFramesMin;
    agl::utl::Parameter<f32> mStressFramesMax;
    agl::utl::Parameter<f32> mSteeringOutputKp;
    agl::utl::Parameter<f32> mSteeringOutputKi;
    agl::utl::Parameter<f32> mSteeringOutputKd;
    agl::utl::Parameter<f32> mSteeringOutputIClamp;
    agl::utl::Parameter<f32> mSteeringOutputIReduceRatio;
    agl::utl::Parameter<f32> mSteeringOutputDLerpRatio;
    agl::utl::Parameter<f32> mSteeringOutputAvoidanceLerpRatio;
    agl::utl::Parameter<f32> mSteeringOutputIIRLerpRatio;
    agl::utl::Parameter<f32> mOverrideSteeringOutputKp;
    agl::utl::Parameter<f32> mOverrideSteeringOutputKi;
    agl::utl::Parameter<f32> mOverrideSteeringOutputKd;
};
BOTW_CHECK_SIZE(GParamListObjectAnimalUnit, 0x134);

inline GParamListObjectAnimalUnit::GParamListObjectAnimalUnit() {
    auto* const obj = &mObj;

    mSpeedActorName.init("", "SpeedActorName", "", obj);
    mBasePlayRate.init(1.0f, "BasePlayRate", "", obj);
    mGearMaxNum.init(4, "GearMaxNum", "", obj);
    mIsSetWaitASAtGear0.init(true, "IsSetWaitASAtGear0", "", obj);
    mStressFramesMin.init(0.0f, "StressFramesMin", "", obj);
    mStressFramesMax.init(0.0f, "StressFramesMax", "", obj);
    mSteeringOutputKp.init(0.6f, "SteeringOutputKp", "", obj);
    mSteeringOutputKi.init(0.15f, "SteeringOutputKi", "", obj);
    mSteeringOutputKd.init(0.002f, "SteeringOutputKd", "", obj);
    mSteeringOutputIClamp.init(1.0f, "SteeringOutputIClamp", "", obj);
    mSteeringOutputIReduceRatio.init(0.0f, "SteeringOutputIReduceRatio", "", obj);
    mSteeringOutputDLerpRatio.init(0.2f, "SteeringOutputDLerpRatio", "", obj);
    mSteeringOutputAvoidanceLerpRatio.init(0.08f, "SteeringOutputAvoidanceLerpRatio", "", obj);
    mSteeringOutputIIRLerpRatio.init(0.4f, "SteeringOutputIIRLerpRatio", "", obj);
    mOverrideSteeringOutputKp.init(-1.0f, "OverrideSteeringOutputKp", "", obj);
    mOverrideSteeringOutputKi.init(-1.0f, "OverrideSteeringOutputKi", "", obj);
    mOverrideSteeringOutputKd.init(-1.0f, "OverrideSteeringOutputKd", "", obj);
}

} // namespace ksys::res
