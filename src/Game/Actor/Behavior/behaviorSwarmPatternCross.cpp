// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSwarmPatternCross.h"

namespace uking::behavior {

void SwarmPatternCross::destroy(SwarmPatternCross* self, u32 flags) {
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

void SwarmPatternCross::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c8a18u, this);
    getStaticParam(&mWidth, "Width");
#endif
}

BOTW_EXPORT(0x029dfc8c, &SwarmPatternCross::destroy);
BOTW_EXPORT(0x029dff40, &SwarmPatternCross::loadParams);

} // namespace uking::behavior
