// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSwarmPatternBeeAttack.h"

namespace uking::behavior {

void SwarmPatternBeeAttack::destroy(SwarmPatternBeeAttack* self, u32 flags) {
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

void SwarmPatternBeeAttack::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c8a18u, this);
    getStaticParam(&mDepth, "Depth");
    getStaticParam(&mWidth, "Width");
#endif
}

BOTW_EXPORT(0x029df6ec, &SwarmPatternBeeAttack::destroy);
BOTW_EXPORT(0x029df950, &SwarmPatternBeeAttack::loadParams);

} // namespace uking::behavior
