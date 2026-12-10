// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGiantDownReaction.h"

namespace uking::behavior {

void GiantDownReaction::enter() {
    mFlag38 = 0;
    mTimer = -1.0f;
}

BOTW_EXPORT(0x029bd3e4, &GiantDownReaction::enter);

void GiantDownReaction::destroy(GiantDownReaction* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, &self->mPartNames[0], 3u, 8u, 0x029bd840u, 0u, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

BOTW_EXPORT(0x029bd36c, &GiantDownReaction::destroy);

} // namespace uking::behavior
