// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSwarmPatternDoubleRing.h"

namespace uking::behavior {

void SwarmPatternDoubleRing::destroy(SwarmPatternDoubleRing* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029c89b4u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SwarmPatternDoubleRing::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c8a18u, this);
    getStaticParam(&mRadius, "Radius");
    getStaticParam(&mCenterOffsetHalf, "CenterOffsetHalf");
#endif
}

BOTW_EXPORT(0x029e0930, &SwarmPatternDoubleRing::destroy);
BOTW_EXPORT(0x029e0b88, &SwarmPatternDoubleRing::loadParams);

} // namespace uking::behavior
