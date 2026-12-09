// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerMove.h"

namespace uking::action {

void PlayerMove::loadParams_() {
    getStaticParam(&mEnergyDash_s, "EnergyDash");
    getStaticParam(&mForceApplyPushAnm_s, "ForceApplyPushAnm");
    getStaticParam(&mEnergyDashTrig_s, "EnergyDashTrig");
    getStaticParam(&mPushContinueTime_s, "PushContinueTime");
    getStaticParam(&mPushStopDistY_s, "PushStopDistY");
    getStaticParam(&mInvalidFallFrame_s, "InvalidFallFrame");
}

BOTW_EXPORT(0x02cb5f5c, &PlayerMove::loadParams_);

} // namespace uking::action
