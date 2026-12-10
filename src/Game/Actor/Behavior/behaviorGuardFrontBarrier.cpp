// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGuardFrontBarrier.h"

namespace uking::behavior {

void GuardFrontBarrier::destroy(GuardFrontBarrier* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029e47d8u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void GuardFrontBarrier::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029e48ecu, this);
    getStaticParam(&mTgtName, "TgtName");
#endif
}

BOTW_EXPORT(0x029c03e4, &GuardFrontBarrier::destroy);
BOTW_EXPORT(0x029c07a0, &GuardFrontBarrier::loadParams);

} // namespace uking::behavior
