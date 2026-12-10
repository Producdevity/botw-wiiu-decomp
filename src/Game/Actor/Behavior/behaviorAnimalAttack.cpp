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

void AnimalAttack::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029ae1bcu, this);
    botw::abi::call<void>(0x02c19c50u, static_cast<void*>(mActor), &mAttackParam);
#endif
}

BOTW_EXPORT(0x029ae4e0, &AnimalAttack::calc);
BOTW_EXPORT(0x029ae4f4, &AnimalAttack::leave);

} // namespace uking::behavior
