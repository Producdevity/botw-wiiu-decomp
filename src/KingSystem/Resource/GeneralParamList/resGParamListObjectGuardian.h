// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectGuardian : public GParamListObject {
  public:
    GParamListObjectGuardian();

    agl::utl::Parameter<s32> mGuardianModelType;
    agl::utl::Parameter<s32> mGuardianControllerType;
    agl::utl::Parameter<f32> mHeadLimitMax;
    agl::utl::Parameter<f32> mHeadLimitMin;
    agl::utl::Parameter<f32> mSightLimitMax;
    agl::utl::Parameter<f32> mSightLimitMin;
    agl::utl::Parameter<f32> mMaxSpeed;
    agl::utl::Parameter<sead::SafeString> mCannonBoneName;
    agl::utl::Parameter<f32> mRapidFireDistance;
};
BOTW_CHECK_SIZE(GParamListObjectGuardian, 0xb4);

inline GParamListObjectGuardian::GParamListObjectGuardian() {
    auto* const obj = &mObj;

    mGuardianModelType.init(0, "GuardianModelType", "", obj);
    mGuardianControllerType.init(0, "GuardianControllerType", "", obj);
    mHeadLimitMax.init(90.0f, "HeadLimitMax", "", obj);
    mHeadLimitMin.init(-90.0f, "HeadLimitMin", "", obj);
    mSightLimitMax.init(90.0f, "SightLimitMax", "", obj);
    mSightLimitMin.init(-90.0f, "SightLimitMin", "", obj);
    mMaxSpeed.init(25.0f, "MaxSpeed", "", obj);
    mCannonBoneName.init("Eye", "CannonBoneName", "", obj);
    mRapidFireDistance.init(10.0f, "RapidFireDistance", "", obj);
}

} // namespace ksys::res
