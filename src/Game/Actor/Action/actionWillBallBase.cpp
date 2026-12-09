// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWillBallBase.h"

namespace uking::action {

void WillBallBase::loadParams_() {
    getStaticParam(&mRotBaseRatio_s, "RotBaseRatio");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mReachRange_s, "ReachRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mTiredAngle_s, "TiredAngle");
    getStaticParam(&mIsIgnoreLastSpRot_s, "IsIgnoreLastSpRot");
    getStaticParam(&mIsAddAABBHeight_s, "IsAddAABBHeight");
    getStaticParam(&mIsGround_s, "IsGround");
    getStaticParam(&mAccel_s, "Accel");
}

BOTW_EXPORT(0x02466d68, &WillBallBase::loadParams_);

} // namespace uking::action
