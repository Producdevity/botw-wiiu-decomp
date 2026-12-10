// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAnimalAttack.h"

namespace uking::behavior {

void AnimalAttack::calc() {
#if BOTW_GUEST_LAYOUT
    if (*mEnableAttack == 0)
        return;
    botw::abi::tail_call<void>(0x029ae1f4u, this);
#endif
}

BOTW_EXPORT(0x029ae4e0, &AnimalAttack::calc);

} // namespace uking::behavior
