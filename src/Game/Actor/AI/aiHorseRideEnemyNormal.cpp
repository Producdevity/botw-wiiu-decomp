// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseRideEnemyNormal.h"

namespace uking::ai {

void HorseRideEnemyNormal::loadParams_() {
    botw::abi::call<void>(0x025c6c6cu, this); // uking::ai::EnemyNormal::loadParams_
    getStaticParam(&mSightAwarenessScale_s, "SightAwarenessScale");
}

BOTW_EXPORT(0x026c5bd0, &HorseRideEnemyNormal::loadParams_);

} // namespace uking::ai
