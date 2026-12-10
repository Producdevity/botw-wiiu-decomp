// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorNoSensorWaterInNoise.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct WaterInActorView {
    BOTW_PAD(0x00, 0x437);
    u8 mInWater;
};
BOTW_CHECK_OFFSET(WaterInActorView, mInWater, 0x437);
#endif
} // namespace

void NoSensorWaterInNoise::calc() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c9224u, this);
    const auto* actor = reinterpret_cast<const WaterInActorView*>(static_cast<void*>(mActor));
    const u8 in_water = actor->mInWater != 0 ? 1u : 0u;
    if (in_water != 0 && mFlag == 0)
        botw::abi::call<void>(0x029c9284u, this);
    else
        botw::abi::call<void>(0x029c9218u, this);
    mFlag = in_water;
#endif
}

void NoSensorWaterInNoise::enter() { mFlag = 0; }

BOTW_EXPORT(0x029c939c, &NoSensorWaterInNoise::enter);

BOTW_EXPORT(0x029c93a8, &NoSensorWaterInNoise::calc);

} // namespace uking::behavior
