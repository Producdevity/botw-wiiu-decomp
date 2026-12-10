// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPriestBossUrbosasFuryEShock.h"

namespace uking::behavior {

void PriestBossUrbosasFuryEShock::enter() { *mDstFlag = *mSrcFlag; }

BOTW_EXPORT(0x029cfde8, &PriestBossUrbosasFuryEShock::enter);

} // namespace uking::behavior
