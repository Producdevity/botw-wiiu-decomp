// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorNoSensorBombLandNoise.h"

namespace uking::behavior {

void NoSensorBombLandNoise::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c9218u, this);
    mHasEmitted = 0;
    mDelayTimer = static_cast<f32>(static_cast<s32>(*mDelayFramesParam));
#endif
}

BOTW_EXPORT(0x029c8d90, &NoSensorBombLandNoise::enter);

} // namespace uking::behavior
