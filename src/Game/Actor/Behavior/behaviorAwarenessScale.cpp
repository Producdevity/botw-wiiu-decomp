// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAwarenessScale.h"

namespace uking::behavior {

void AwarenessScale::handlePendingChildChange_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x037b7e9cu, this, static_cast<u32>(static_cast<u16>(mChildIdx)),
                               0u);
#endif
}

void* AwarenessScale::getChild(u32 idx) {
#if BOTW_GUEST_LAYOUT
    const u32 offset = idx < static_cast<u32>(mChildCount) ? (idx << 2) : 0u;
    const u32 elem_addr = mChildren.raw() + offset;
    return static_cast<void*>(*botw::guest_to_host<const gptr<void>>(elem_addr));
#else
    (void)idx;
    return nullptr;
#endif
}

void AwarenessScale::postLeave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x037b7cd4u, this, 0xffffu);
#endif
}

BOTW_EXPORT(0x025078b8, &AwarenessScale::handlePendingChildChange_);
BOTW_EXPORT(0x025078cc, &AwarenessScale::getChild);
BOTW_EXPORT(0x025078f4, &AwarenessScale::postLeave);

} // namespace uking::behavior
