// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelNavMoveTarget.h"

namespace uking::ai {

void LynelNavMoveTarget::loadParams_() {
    botw::abi::call<void>(0x02745a48u, this); // base::loadParams_
    getStaticParam(&mStopGear_s, "StopGear");
    getStaticParam(&mCliffCheckDist_s, "CliffCheckDist");
}

BOTW_EXPORT(0x02746e90, &LynelNavMoveTarget::loadParams_);

} // namespace uking::ai
