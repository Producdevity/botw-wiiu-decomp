// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAnimalCounterFlagOn.h"

namespace uking::behavior {

void AnimalCounterFlagOn::enter() {
    if (static_cast<u8*>(mCounterFlag))
        *mCounterFlag = 1;
}

void AnimalCounterFlagOn::leave() {
    if (static_cast<u8*>(mCounterFlag))
        *mCounterFlag = 0;
}

BOTW_EXPORT(0x029ae688, &AnimalCounterFlagOn::enter);
BOTW_EXPORT(0x029ae6a4, &AnimalCounterFlagOn::leave);

} // namespace uking::behavior
