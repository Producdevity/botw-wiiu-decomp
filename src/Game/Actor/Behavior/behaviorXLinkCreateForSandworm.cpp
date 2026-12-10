// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorXLinkCreateForSandworm.h"

namespace uking::behavior {

void XLinkCreateForSandworm::destroy(XLinkCreateForSandworm* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, &self->mStateA, 2u);
    botw::abi::call<void>(0x029cc964u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void XLinkCreateForSandworm::calc() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029cca00u, this);
    botw::abi::call<void>(0x029e3e90u, this);
#endif
}

void XLinkCreateForSandworm::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029ccb84u, this);
    mStateB = -1;
    mStateA = -1;
#endif
}

BOTW_EXPORT(0x029e3cf8, &XLinkCreateForSandworm::destroy);
BOTW_EXPORT(0x029e3f38, &XLinkCreateForSandworm::calc);
BOTW_EXPORT(0x029e3f6c, &XLinkCreateForSandworm::leave);

} // namespace uking::behavior
