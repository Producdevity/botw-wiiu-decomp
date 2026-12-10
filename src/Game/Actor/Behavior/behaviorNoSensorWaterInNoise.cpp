// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorNoSensorWaterInNoise.h"

namespace uking::behavior {

void NoSensorWaterInNoise::enter() { mFlag = 0; }

BOTW_EXPORT(0x029c939c, &NoSensorWaterInNoise::enter);

} // namespace uking::behavior
