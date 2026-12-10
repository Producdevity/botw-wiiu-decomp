// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorClearFadeInCreate.h"

namespace uking::behavior {

void ClearFadeInCreate::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x0379a7a8u, static_cast<void*>(mActor));
#endif
}

BOTW_EXPORT(0x029b39fc, &ClearFadeInCreate::enter);

} // namespace uking::behavior
