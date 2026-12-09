// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalRoamCheckWater.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AnimalRoamCheckWater::loadParams_() {
    botw::abi::call<void>(0x024db87cu, this); // uking::ai::AnimalRoam::loadParams_
    getStaticParam(&mWaterLevelLimitLower_s, "WaterLevelLimitLower");
    getStaticParam(&mWaterLevelLimitUpper_s, "WaterLevelLimitUpper");
}

bool AnimalRoamCheckWater::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024db518u, this, heap);
}

void AnimalRoamCheckWater::leave_() { botw::abi::call<void>(0x024db878u, this); }

BOTW_EXPORT(0x024dceb8, &AnimalRoamCheckWater::loadParams_);

BOTW_EXPORT(0x024dcbd0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024db4c4u>);
BOTW_EXPORT(0x024dcc24, &AnimalRoamCheckWater::init_);
BOTW_EXPORT(0x024dceb4, &AnimalRoamCheckWater::leave_);
BOTW_EXPORT(0x024dd5f4, &aiHandlePendingChildChange);

} // namespace uking::ai
