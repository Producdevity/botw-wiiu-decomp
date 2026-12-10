// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetAttensionASEvent.h"

namespace uking::behavior {

void SetAttensionASEvent::enter() {
#if BOTW_GUEST_LAYOUT
    mIsTriggered = 0;
    if (botw::abi::call<s32>(0x029534d8u, static_cast<void*>(mActor), 0u, 0u, 0u, 0u) != 0)
        botw::abi::call<void>(0x029d3cdcu, this);
#endif
}

BOTW_EXPORT(0x029d3cf4, &SetAttensionASEvent::enter);

void SetAttensionASEvent::calc() {
#if BOTW_GUEST_LAYOUT
    const s32 active = botw::abi::call<s32>(0x029534d8u, mActor.raw(), 0u, 0u, 0u, 0u);
    if (mIsTriggered != 0) {
        if (active == 0)
            botw::abi::call<void>(0x029d3d48u, this);
    } else if (active != 0) {
        botw::abi::call<void>(0x029d3cdcu, this);
    }
#endif
}

void SetAttensionASEvent::leave() {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(0x029534d8u, mActor.raw(), 0u, 0u, 0u, 0u) != 0 ||
        botw::abi::call<s32>(0x02953444u, mActor.raw(), 0u, 0u, 0u, 0u) != 0) {
        botw::abi::call<void>(0x0339bd38u, mActor.raw(), &mEventName);
    }
#endif
}

BOTW_EXPORT(0x029d3d60, &SetAttensionASEvent::calc);
BOTW_EXPORT(0x029d3de0, &SetAttensionASEvent::leave);

} // namespace uking::behavior
