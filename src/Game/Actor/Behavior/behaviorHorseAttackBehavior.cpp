// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorHorseAttackBehavior.h"

namespace uking::behavior {

void HorseAttackBehavior::enter() { mAttackState = 0u; }

BOTW_EXPORT(0x029c1820, &HorseAttackBehavior::enter);

} // namespace uking::behavior
