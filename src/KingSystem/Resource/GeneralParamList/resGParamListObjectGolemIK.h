// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectGolemIK : public GParamListObject {
  public:
    GParamListObjectGolemIK();

    agl::utl::Parameter<f32> mFootRayCheckDist;
    agl::utl::Parameter<f32> mFootDownRatio;
    agl::utl::Parameter<f32> mFootUpRatio;
    agl::utl::Parameter<f32> mKneeExtendL;
    agl::utl::Parameter<f32> mKneeShrinkL;
    agl::utl::Parameter<f32> mFootExtendL;
    agl::utl::Parameter<f32> mFootShrinkL;
    agl::utl::Parameter<f32> mKneeExtendR;
    agl::utl::Parameter<f32> mKneeShrinkR;
    agl::utl::Parameter<f32> mFootExtendR;
    agl::utl::Parameter<f32> mFootShrinkR;
    agl::utl::Parameter<f32> mArmRayCheckDist;
    agl::utl::Parameter<f32> mArmDownRatio;
    agl::utl::Parameter<f32> mArmUpRatio;
    agl::utl::Parameter<f32> mElbowExtendL;
    agl::utl::Parameter<f32> mElbowShrinkL;
    agl::utl::Parameter<f32> mWristExtendL;
    agl::utl::Parameter<f32> mWristShrinkL;
    agl::utl::Parameter<f32> mElbowExtendR;
    agl::utl::Parameter<f32> mElbowShrinkR;
    agl::utl::Parameter<f32> mWristExtendR;
    agl::utl::Parameter<f32> mWristShrinkR;
    agl::utl::Parameter<f32> mWaistRotateRatio;
    agl::utl::Parameter<f32> mWaistMorphRatio;
    agl::utl::Parameter<f32> mWaistResetMorphRatio;
};
BOTW_CHECK_SIZE(GParamListObjectGolemIK, 0x1b0);

inline GParamListObjectGolemIK::GParamListObjectGolemIK() {
    auto* const obj = &mObj;

    mFootRayCheckDist.init(3.0f, "FootRayCheckDist", "", obj);
    mFootDownRatio.init(0.2f, "FootDownRatio", "", obj);
    mFootUpRatio.init(0.1f, "FootUpRatio", "", obj);
    mKneeExtendL.init(0.5f, "KneeExtendL", "", obj);
    mKneeShrinkL.init(0.5f, "KneeShrinkL", "", obj);
    mFootExtendL.init(0.5f, "FootExtendL", "", obj);
    mFootShrinkL.init(0.5f, "FootShrinkL", "", obj);
    mKneeExtendR.init(0.5f, "KneeExtendR", "", obj);
    mKneeShrinkR.init(0.5f, "KneeShrinkR", "", obj);
    mFootExtendR.init(0.5f, "FootExtendR", "", obj);
    mFootShrinkR.init(0.5f, "FootShrinkR", "", obj);
    mArmRayCheckDist.init(3.0f, "ArmRayCheckDist", "", obj);
    mArmDownRatio.init(0.05f, "ArmDownRatio", "", obj);
    mArmUpRatio.init(0.05f, "ArmUpRatio", "", obj);
    mElbowExtendL.init(0.5f, "ElbowExtendL", "", obj);
    mElbowShrinkL.init(0.5f, "ElbowShrinkL", "", obj);
    mWristExtendL.init(0.5f, "WristExtendL", "", obj);
    mWristShrinkL.init(0.5f, "WristShrinkL", "", obj);
    mElbowExtendR.init(0.5f, "ElbowExtendR", "", obj);
    mElbowShrinkR.init(0.5f, "ElbowShrinkR", "", obj);
    mWristExtendR.init(0.5f, "WristExtendR", "", obj);
    mWristShrinkR.init(0.5f, "WristShrinkR", "", obj);
    mWaistRotateRatio.init(0.5f, "WaistRotateRatio", "", obj);
    mWaistMorphRatio.init(0.2f, "WaistMorphRatio", "", obj);
    mWaistResetMorphRatio.init(0.1f, "WaistResetMorphRatio", "", obj);
}

} // namespace ksys::res
