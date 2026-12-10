// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorIgnoreGiantArmorCondition.h"

namespace uking::behavior {

void IgnoreGiantArmorCondition::enter() { *mIgnoreFlag = 1; }

void IgnoreGiantArmorCondition::leave() { *mIgnoreFlag = 0; }

BOTW_EXPORT(0x029c2e54, &IgnoreGiantArmorCondition::enter);
BOTW_EXPORT(0x029c2e68, &IgnoreGiantArmorCondition::leave);

} // namespace uking::behavior
