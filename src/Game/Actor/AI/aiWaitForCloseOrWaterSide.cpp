// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWaitForCloseOrWaterSide.h"

namespace uking::ai {

void WaitForCloseOrWaterSide::loadParams_() {
    botw::abi::call<void>(0x02965930u, this); // uking::ai::WaitForTargetClose::loadParams_
    getStaticParam(&mDistFromWater_s, "DistFromWater");
}

BOTW_EXPORT(0x02965054, &WaitForCloseOrWaterSide::loadParams_);

} // namespace uking::ai
