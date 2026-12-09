// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectMotorcycle : public GParamListObject {
  public:
    GParamListObjectMotorcycle();

    agl::utl::Parameter<f32> mPitchDampingCoefficient;
    agl::utl::Parameter<f32> mDriftAllowSpeedKPH;
    agl::utl::Parameter<f32> mDriftAbortSpeedKPH;
    agl::utl::Parameter<f32> mDriftAllowSteerRate;
    agl::utl::Parameter<f32> mDriftAbortSteerRate;
    agl::utl::Parameter<f32> mDriftRearAngleRate;
    agl::utl::Parameter<f32> mDriftSpeedRate;
    agl::utl::Parameter<f32> mManualWheelieAllowAngleFront;
    agl::utl::Parameter<f32> mManualWheelieAllowAngleRear;
    agl::utl::Parameter<f32> mManualWheelieLastSec;
    agl::utl::Parameter<f32> mWheelieLastSecInMidAir;
    agl::utl::Parameter<f32> mManualControlProhibitSecAfterWheelie;
    agl::utl::Parameter<f32> mWheelieRevertPower;
    agl::utl::Parameter<f32> mWheelieRevertPowerSec;
    agl::utl::Parameter<f32> mManualWheelieRiseDegDelta;
    agl::utl::Parameter<f32> mWheelieLaunchRiseDegDelta;
    agl::utl::Parameter<f32> mEngineBrakeMaxPower;
    agl::utl::Parameter<f32> mBackwardEngineBrakePower;
    agl::utl::Parameter<f32> mSlipStartAngle;
    agl::utl::Parameter<f32> mSlipThresholdPower;
    agl::utl::Parameter<f32> mSlipPowerMax;
    agl::utl::Parameter<sead::Vector3f> mWristBindRotation;
    agl::utl::Parameter<sead::Vector3f> mWristBindTranslation;
    agl::utl::Parameter<f32> mPostureLimitAngle;
    agl::utl::Parameter<f32> mInvalidPostureLimitSec;
    agl::utl::Parameter<f32> mFallOverThresholdAngle;
    agl::utl::Parameter<f32> mJumpIntervalSec;
    agl::utl::Parameter<f32> mFullEnergyLastSec;
    agl::utl::Parameter<f32> mWheelieLaunchJumpProhibitSec;
    agl::utl::Parameter<f32> mSlowModeTargetSpeedKPH2;
    agl::utl::Parameter<f32> mSlowDriftTargetSpeedKPH2;
    agl::utl::Parameter<f32> mSlowModeTransitionSec;
    agl::utl::Parameter<f32> mSlowSlipThresholdKPH;
    agl::utl::Parameter<f32> mSlowSlipThresholdPower;
    agl::utl::Parameter<f32> mSlowSlipThresholdSec;
    agl::utl::Parameter<f32> mJumpRearWheelRotateRadPerSec;
    agl::utl::Parameter<f32> mWeaponThrowModeSpeedKPH2;
};
BOTW_CHECK_SIZE(GParamListObjectMotorcycle, 0x280);

inline GParamListObjectMotorcycle::GParamListObjectMotorcycle() {
    auto* const obj = &mObj;

    mPitchDampingCoefficient.init(0.2f, "PitchDampingCoefficient", "", obj);
    mDriftAllowSpeedKPH.init(45.0f, "DriftAllowSpeedKPH", "", obj);
    mDriftAbortSpeedKPH.init(30.0f, "DriftAbortSpeedKPH", "", obj);
    mDriftAllowSteerRate.init(0.6f, "DriftAllowSteerRate", "", obj);
    mDriftAbortSteerRate.init(0.1f, "DriftAbortSteerRate", "", obj);
    mDriftRearAngleRate.init(-2.5f, "DriftRearAngleRate", "", obj);
    mDriftSpeedRate.init(0.75f, "DriftSpeedRate", "", obj);
    mManualWheelieAllowAngleFront.init(15.0f, "ManualWheelieAllowAngleFront", "", obj);
    mManualWheelieAllowAngleRear.init(30.0f, "ManualWheelieAllowAngleRear", "", obj);
    mManualWheelieLastSec.init(2.5f, "ManualWheelieLastSec", "", obj);
    mWheelieLastSecInMidAir.init(0.5f, "WheelieLastSecInMidAir", "", obj);
    mManualControlProhibitSecAfterWheelie.init(1.0f, "ManualControlProhibitSecAfterWheelie", "",
                                               obj);
    mWheelieRevertPower.init(4.0f, "WheelieRevertPower", "", obj);
    mWheelieRevertPowerSec.init(0.5f, "WheelieRevertPowerSec", "", obj);
    mManualWheelieRiseDegDelta.init(3.0f, "ManualWheelieRiseDegDelta", "", obj);
    mWheelieLaunchRiseDegDelta.init(1.0f, "WheelieLaunchRiseDegDelta", "", obj);
    mEngineBrakeMaxPower.init(100.0f, "EngineBrakeMaxPower", "", obj);
    mBackwardEngineBrakePower.init(400.0f, "BackwardEngineBrakePower", "", obj);
    mSlipStartAngle.init(50.0f, "SlipStartAngle", "", obj);
    mSlipThresholdPower.init(2500.0f, "SlipThresholdPower", "", obj);
    mSlipPowerMax.init(1800.0f, "SlipPowerMax", "", obj);
    mWristBindRotation.init({-1.72f, -1.84f, -2.9f}, "WristBindRotation", "", obj);
    mWristBindTranslation.init({0.355f, 0.08f, -0.145f}, "WristBindTranslation", "", obj);
    mPostureLimitAngle.init(90.0f, "PostureLimitAngle", "", obj);
    mInvalidPostureLimitSec.init(0.6f, "InvalidPostureLimitSec", "", obj);
    mFallOverThresholdAngle.init(75.0f, "FallOverThresholdAngle", "", obj);
    mJumpIntervalSec.init(1.0f, "JumpIntervalSec", "", obj);
    mFullEnergyLastSec.init(240.0f, "FullEnergyLastSec", "", obj);
    mWheelieLaunchJumpProhibitSec.init(0.1f, "WheelieLaunchJumpProhibitSec", "", obj);
    mSlowModeTargetSpeedKPH2.init(400.0f, "SlowModeTargetSpeedKPH2", "", obj);
    mSlowDriftTargetSpeedKPH2.init(3200.0f, "SlowDriftTargetSpeedKPH2", "", obj);
    mSlowModeTransitionSec.init(2.0f, "SlowModeTransitionSec", "", obj);
    mSlowSlipThresholdKPH.init(5.0f, "SlowSlipThresholdKPH", "", obj);
    mSlowSlipThresholdPower.init(1200.0f, "SlowSlipThresholdPower", "", obj);
    mSlowSlipThresholdSec.init(0.2f, "SlowSlipThresholdSec", "", obj);
    mJumpRearWheelRotateRadPerSec.init(1.0f, "JumpRearWheelRotateRadPerSec", "", obj);
    mWeaponThrowModeSpeedKPH2.init(800.0f, "WeaponThrowModeSpeedKPH2", "", obj);
}

} // namespace ksys::res
