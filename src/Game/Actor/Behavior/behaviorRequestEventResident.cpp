// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorRequestEventResident.h"

namespace uking::behavior {

void RequestEventResident::destroy(RequestEventResident* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x02b27110u, &self->mEventHandle, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void RequestEventResident::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = static_cast<void*>(mActor);
    botw::abi::call<void>(0x02b271d4u, &mEventHandle, actor, &mEventName, &mEntryPointName);
    botw::abi::call<void>(0x02b27414u, &mEventHandle);
    botw::abi::call<void>(0x02b273a4u, &mEventHandle, actor);
#endif
}

void RequestEventResident::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x02b27174u, &mEventHandle);
#endif
}

BOTW_EXPORT(0x029d08d4, &RequestEventResident::destroy);
BOTW_EXPORT(0x029d0930, &RequestEventResident::enter);
BOTW_EXPORT(0x029d0990, &RequestEventResident::leave);

} // namespace uking::behavior
