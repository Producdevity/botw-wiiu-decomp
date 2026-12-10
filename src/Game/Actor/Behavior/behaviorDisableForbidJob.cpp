// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorDisableForbidJob.h"

namespace uking::behavior {

void DisableForbidJob::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x0379c1b4u, static_cast<void*>(mActor), 45, 1);
#endif
}

void DisableForbidJob::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x0379c1b4u, static_cast<void*>(mActor), 45, 0);
#endif
}

BOTW_EXPORT(0x029b6cf8, &DisableForbidJob::enter);
BOTW_EXPORT(0x029b6d0c, &DisableForbidJob::leave);

} // namespace uking::behavior
