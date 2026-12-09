// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerShieldRideMove.h"

namespace uking::action {

void PlayerShieldRideMove::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mContJumpSpeedF_s, "ContJumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mContJumpInterval_s, "ContJumpInterval");
    getStaticParam(&mShieldBreakHeight_s, "ShieldBreakHeight");
    getStaticParam(&mFinishSpeed_s, "FinishSpeed");
    getStaticParam(&mMaxJumpSpeed_s, "MaxJumpSpeed");
    getStaticParam(&mLandSEOnInAirFrame_s, "LandSEOnInAirFrame");
}

BOTW_EXPORT(0x02ccf740, &PlayerShieldRideMove::loadParams_);

} // namespace uking::action
