// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorLookAtOwnedHorse.h"

namespace uking::behavior {

void LookAtOwnedHorse::destroy(LookAtOwnedHorse* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029c2fc4u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void LookAtOwnedHorse::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c36d8u, this);
    getStaticParam(&mDistance, "Distance");
#endif
}

BOTW_EXPORT(0x029c4624, &LookAtOwnedHorse::destroy);
BOTW_EXPORT(0x029c491c, &LookAtOwnedHorse::loadParams);

} // namespace uking::behavior
