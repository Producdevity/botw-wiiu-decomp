// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorCancelMessageSendToParts.h"

namespace uking::behavior {

void CancelMessageSendToParts::destroy(CancelMessageSendToParts* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, &self->mTargetHandle);
    botw::abi::call<void>(0x029c6038u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

BOTW_EXPORT(0x029b2a70, &CancelMessageSendToParts::destroy);

} // namespace uking::behavior
