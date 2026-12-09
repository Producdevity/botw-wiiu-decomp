// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerRideHorse.h"

namespace uking::ai {

void PlayerRideHorse::loadParams_() {
    getStaticParam(&mDoForbidTime_s, "DoForbidTime");
    getStaticParam(&mThrowPowerY_s, "ThrowPowerY");
    getStaticParam(&mThrowPowerF_s, "ThrowPowerF");
    getStaticParam(&mBackDismountSpeed_s, "BackDismountSpeed");
    getStaticParam(&mWaistAngleApplyRateFoward_s, "WaistAngleApplyRateFoward");
    getStaticParam(&mWaistAngleApplyRateBack_s, "WaistAngleApplyRateBack");
    getStaticParam(&mMoveNoise_s, "MoveNoise");
    getStaticParam(&mSwordAttackNoise_s, "SwordAttackNoise");
    getStaticParam(&mAimAngleAddApplyAngle_s, "AimAngleAddApplyAngle");
    getStaticParam(&mAimAngleAdd_s, "AimAngleAdd");
    getStaticParam(&mAimAngleAddApplySpeed_s, "AimAngleAddApplySpeed");
    getStaticParam(&mLowerAngleWaitTime_s, "LowerAngleWaitTime");
    getDynamicParam(&mHasToPlayRidingOnAS_d, "HasToPlayRidingOnAS");
    getStaticParam(&mLynelRodeoCutNum_s, "LynelRodeoCutNum");
}

BOTW_EXPORT(0x02d2a6c8, &PlayerRideHorse::loadParams_);

} // namespace uking::ai
