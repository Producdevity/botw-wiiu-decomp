// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossMove.h"

namespace uking::action {

void PriestBossMove::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mWallHitLimitTime_s, "WallHitLimitTime");
    getStaticParam(&mMoveAngCliffLimitTime_s, "MoveAngCliffLimitTime");
    getStaticParam(&mNotMoveLimitTime_s, "NotMoveLimitTime");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mInitRotSpd_s, "InitRotSpd");
    getStaticParam(&mAccRotSpd_s, "AccRotSpd");
    getStaticParam(&mMaxRotSpd_s, "MaxRotSpd");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mFrontCliffDistance_s, "FrontCliffDistance");
    getStaticParam(&mFrontCliffAngle_s, "FrontCliffAngle");
    getStaticParam(&mJumpUpSpeedReduceRatio_s, "JumpUpSpeedReduceRatio");
    getStaticParam(&mNotMoveDistanceThreshold_s, "NotMoveDistanceThreshold");
    getStaticParam(&mFollowGround_s, "FollowGround");
    getStaticParam(&mIgnoreLastCurve_s, "IgnoreLastCurve");
    getStaticParam(&mIgnoreDecelerationFrontCliff_s, "IgnoreDecelerationFrontCliff");
    getStaticParam(&mIgnoreMoveDirCoHit_s, "IgnoreMoveDirCoHit");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mMoveTargetPos_d, "MoveTargetPos");
}

BOTW_EXPORT(0x0208ece0, &PriestBossMove::loadParams_);

} // namespace uking::action
