// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectCamera : public GParamListObject {
  public:
    GParamListObjectCamera();

    agl::utl::Parameter<f32> mDefaultConnectScaleAfterEvent;
    agl::utl::Parameter<f32> mLatConnectRateAfterEvent;
    agl::utl::Parameter<f32> mLngConnectRateAfterEvent;
    agl::utl::Parameter<f32> mDistConnectRateAfterEvent;
    agl::utl::Parameter<f32> mFovyConnectRateAfterEvent;
    agl::utl::Parameter<f32> mConnectAfterEventMin;
    agl::utl::Parameter<f32> mConnectAfterEventMax;
    agl::utl::Parameter<f32> mRoofGradientNearHighWeight;
    agl::utl::Parameter<f32> mRoofGradientFarHighWeight;
    agl::utl::Parameter<f32> mRoofGradientNearLowWeight;
    agl::utl::Parameter<f32> mRoofGradientFarLowWeight;
};
BOTW_CHECK_SIZE(GParamListObjectCamera, 0xd0);

inline GParamListObjectCamera::GParamListObjectCamera() {
    auto* const obj = &mObj;

    mDefaultConnectScaleAfterEvent.init(1.0f, "DefaultConnectScaleAfterEvent", "", obj);
    mLatConnectRateAfterEvent.init(1.5f, "LatConnectRateAfterEvent", "", obj);
    mLngConnectRateAfterEvent.init(0.75f, "LngConnectRateAfterEvent", "", obj);
    mDistConnectRateAfterEvent.init(3.0f, "DistConnectRateAfterEvent", "", obj);
    mFovyConnectRateAfterEvent.init(0.0f, "FovyConnectRateAfterEvent", "", obj);
    mConnectAfterEventMin.init(30.0f, "ConnectAfterEventMin", "", obj);
    mConnectAfterEventMax.init(1000.0f, "ConnectAfterEventMax", "", obj);
    mRoofGradientNearHighWeight.init(0.0f, "RoofGradientNearHighWeight", "", obj);
    mRoofGradientFarHighWeight.init(0.0f, "RoofGradientFarHighWeight", "", obj);
    mRoofGradientNearLowWeight.init(0.0f, "RoofGradientNearLowWeight", "", obj);
    mRoofGradientFarLowWeight.init(0.0f, "RoofGradientFarLowWeight", "", obj);
}

} // namespace ksys::res
