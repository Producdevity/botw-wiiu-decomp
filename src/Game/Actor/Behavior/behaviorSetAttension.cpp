// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetAttension.h"

namespace uking::behavior {

void SetAttension::enter() {
#if BOTW_GUEST_LAYOUT
    const u32 mode = static_cast<u32>(*mMode);
    if (mode == 0u || mode == 2u)
        botw::abi::tail_call<void>(0x0339bd38u, static_cast<void*>(mActor), &mTargetName);
    else if (mode == 1u || mode == 3u)
        botw::abi::tail_call<void>(0x0339bd18u, static_cast<void*>(mActor), &mTargetName);
#endif
}

void SetAttension::leave() {
#if BOTW_GUEST_LAYOUT
    const u32 mode = static_cast<u32>(*mMode);
    if (mode == 0u)
        botw::abi::tail_call<void>(0x0339bd18u, static_cast<void*>(mActor), &mTargetName);
    else if (mode == 1u)
        botw::abi::tail_call<void>(0x0339bd38u, static_cast<void*>(mActor), &mTargetName);
#endif
}

BOTW_EXPORT(0x029d3ad8, &SetAttension::enter);
BOTW_EXPORT(0x029d3b1c, &SetAttension::leave);

} // namespace uking::behavior
