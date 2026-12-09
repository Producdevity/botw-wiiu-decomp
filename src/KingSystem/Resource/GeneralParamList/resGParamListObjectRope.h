// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectRope : public GParamListObject {
  public:
    GParamListObjectRope();

    agl::utl::Parameter<bool> mIsAllowCutting;
    agl::utl::Parameter<bool> mIsSetupKeyframed;
    agl::utl::Parameter<f32> mBoneEffectiveLength;
    agl::utl::Parameter<bool> mIsInterpolateEdge;
    agl::utl::Parameter<bool> mIsDeformable;
    agl::utl::Parameter<bool> mIsOneBoneOneShape;
    agl::utl::Parameter<f32> mSplineOffsetRateA;
    agl::utl::Parameter<f32> mSplineOffsetRateB;
    agl::utl::Parameter<f32> mSplineOffsetRateC;
    agl::utl::Parameter<f32> mMtxEndPosOffsetLength;
};
BOTW_CHECK_SIZE(GParamListObjectRope, 0xc0);

inline GParamListObjectRope::GParamListObjectRope() {
    auto* const obj = &mObj;

    mIsAllowCutting.init(true, "IsAllowCutting", "", obj);
    mIsSetupKeyframed.init(false, "IsSetupKeyframed", "", obj);
    mBoneEffectiveLength.init(0.1f, "BoneEffectiveLength", "", obj);
    mIsInterpolateEdge.init(true, "IsInterpolateEdge", "", obj);
    mIsDeformable.init(true, "IsDeformable", "", obj);
    mIsOneBoneOneShape.init(false, "IsOneBoneOneShape", "", obj);
    mSplineOffsetRateA.init(0.0f, "SplineOffsetRateA", "", obj);
    mSplineOffsetRateB.init(0.0f, "SplineOffsetRateB", "", obj);
    mSplineOffsetRateC.init(0.0f, "SplineOffsetRateC", "", obj);
    mMtxEndPosOffsetLength.init(0.0f, "MtxEndPosOffsetLength", "", obj);
}

} // namespace ksys::res
