// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorLynelGearAttackCollision.h"

namespace uking::behavior {

void LynelGearAttackCollision::enter() {
    mState = 0u;
    mActive = 0;
    mParam40 = 20.0f;
    mParam48 = -1.0f;
    mParam44 = 20.0f;
}

BOTW_EXPORT(0x029c5360, &LynelGearAttackCollision::enter);

} // namespace uking::behavior
