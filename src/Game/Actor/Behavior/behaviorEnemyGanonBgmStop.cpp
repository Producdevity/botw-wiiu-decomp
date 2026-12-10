// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorEnemyGanonBgmStop.h"

namespace uking::behavior {

void EnemyGanonBgmStop::enter() { mStopped = 0; }

BOTW_EXPORT(0x029b9428, &EnemyGanonBgmStop::enter);

} // namespace uking::behavior
