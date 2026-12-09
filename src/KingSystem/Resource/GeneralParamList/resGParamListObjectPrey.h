// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectPrey : public GParamListObject {
  public:
    GParamListObjectPrey();

    agl::utl::Parameter<f32> mEatActorFindRadius;
    agl::utl::Parameter<f32> mEatActorFindRotDegree;
    agl::utl::Parameter<f32> mWaitTimeForStartEat;
    agl::utl::Parameter<bool> mIsEnableGroupEscape;
    agl::utl::Parameter<f32> mAimEscapeOffsetRate;
};
BOTW_CHECK_SIZE(GParamListObjectPrey, 0x70);

inline GParamListObjectPrey::GParamListObjectPrey() {
    auto* const obj = &mObj;

    mEatActorFindRadius.init(-1.0f, "EatActorFindRadius", "", obj);
    mEatActorFindRotDegree.init(135.0f, "EatActorFindRotDegree", "", obj);
    mWaitTimeForStartEat.init(150.0f, "WaitTimeForStartEat", "", obj);
    mIsEnableGroupEscape.init(true, "IsEnableGroupEscape", "", obj);
    mAimEscapeOffsetRate.init(1.0f, "AimEscapeOffsetRate", "", obj);
}

} // namespace ksys::res
