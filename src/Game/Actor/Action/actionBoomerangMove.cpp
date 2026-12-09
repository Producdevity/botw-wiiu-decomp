// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBoomerangMove.h"

namespace uking::action {

void BoomerangMove::loadParams_() {
    getStaticParam(&mPreCurveTimer_s, "PreCurveTimer");
    getStaticParam(&mRadSpeed_s, "RadSpeed");
    getStaticParam(&mCurveSpeedRate_s, "CurveSpeedRate");
    getStaticParam(&mStraightSpeedRate_s, "StraightSpeedRate");
    getStaticParam(&mCurvePredictFrame_s, "CurvePredictFrame");
    getStaticParam(&mCurveCheckYDist_s, "CurveCheckYDist");
    getStaticParam(&mStraightPredictFrame_s, "StraightPredictFrame");
    getStaticParam(&mStraightCheckYDist_s, "StraightCheckYDist");
    getStaticParam(&mFlyLimitTime_s, "FlyLimitTime");
    getStaticParam(&mCatchAttentionName_s, "CatchAttentionName");
    getStaticParam(&mTargetOffset_s, "TargetOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0212094c, &BoomerangMove::loadParams_);

} // namespace uking::action
