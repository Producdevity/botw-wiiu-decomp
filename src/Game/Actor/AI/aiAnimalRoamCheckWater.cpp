// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalRoamCheckWater.h"

namespace uking::ai {

void AnimalRoamCheckWater::loadParams_() {
    botw::abi::call<void>(0x024db87cu, this); // uking::ai::AnimalRoam::loadParams_
    getStaticParam(&mWaterLevelLimitLower_s, "WaterLevelLimitLower");
    getStaticParam(&mWaterLevelLimitUpper_s, "WaterLevelLimitUpper");
}

BOTW_EXPORT(0x024dceb8, &AnimalRoamCheckWater::loadParams_);

} // namespace uking::ai
