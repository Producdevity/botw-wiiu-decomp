// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGiantDownReaction.h"

namespace uking::behavior {

void GiantDownReaction::enter() {
    mFlag38 = 0;
    mTimer = -1.0f;
}

BOTW_EXPORT(0x029bd3e4, &GiantDownReaction::enter);

} // namespace uking::behavior
