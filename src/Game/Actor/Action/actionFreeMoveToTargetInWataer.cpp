// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreeMoveToTargetInWataer.h"

namespace uking::action {

void FreeMoveToTargetInWataer::loadParams_() {
    botw::abi::call<void>(0x0222f33cu, this); // uking::action::FreeMoveToTarget::loadParams_
    getStaticParam(&mAllowMoveWaterDepth_s, "AllowMoveWaterDepth");
    getStaticParam(&mForceTurnLimitSpeedStream_s, "ForceTurnLimitSpeedStream");
    getStaticParam(&mIsForceTurnAgainstStream_s, "IsForceTurnAgainstStream");
    getStaticParam(&mForceUseFrontDir_s, "ForceUseFrontDir");
}

BOTW_EXPORT(0x0222fcdc, &FreeMoveToTargetInWataer::loadParams_);

} // namespace uking::action
