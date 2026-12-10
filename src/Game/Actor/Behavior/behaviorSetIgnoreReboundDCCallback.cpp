// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetIgnoreReboundDCCallback.h"

namespace uking::behavior {

void SetIgnoreReboundDCCallback::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x0294f828u, static_cast<void*>(mActor), &mCallbackNode);
#endif
}

BOTW_EXPORT(0x029d69c8, &SetIgnoreReboundDCCallback::leave);

} // namespace uking::behavior
