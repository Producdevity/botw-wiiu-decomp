// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNavMoveTargetWithJumpWater.h"

namespace uking::ai {

void NavMoveTargetWithJumpWater::loadParams_() {
    botw::abi::call<void>(0x02780ac4u, this); // uking::ai::NavMoveTarget::loadParams_
    getStaticParam(&mJumpDist_s, "JumpDist");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mWaterCheckDist_s, "WaterCheckDist");
    getStaticParam(&mIsCheckDamage_s, "IsCheckDamage");
}

BOTW_EXPORT(0x02785490, &NavMoveTargetWithJumpWater::loadParams_);

} // namespace uking::ai
