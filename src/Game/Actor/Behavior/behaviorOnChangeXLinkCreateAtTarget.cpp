// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOnChangeXLinkCreateAtTarget.h"

namespace uking::behavior {

void OnChangeXLinkCreateAtTarget::destroy(OnChangeXLinkCreateAtTarget* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029caa3cu, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void OnChangeXLinkCreateAtTarget::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029caa70u, this);
    getStaticParam(&mTargetUniqueName, "TargetUniqueName");
#endif
}

BOTW_EXPORT(0x029cac80, &OnChangeXLinkCreateAtTarget::destroy);
BOTW_EXPORT(0x029cafec, &OnChangeXLinkCreateAtTarget::loadParams);

} // namespace uking::behavior
