// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSwarmPatternHoldHomePos.h"

namespace uking::behavior {

void SwarmPatternHoldHomePos::destroy(SwarmPatternHoldHomePos* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029df1c0u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SwarmPatternHoldHomePos::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029df368u, this);
    getStaticParam(&mRotateType, "RotateType");
#endif
}

BOTW_EXPORT(0x029e0ec4, &SwarmPatternHoldHomePos::destroy);
BOTW_EXPORT(0x029e0f28, &SwarmPatternHoldHomePos::loadParams);

} // namespace uking::behavior
