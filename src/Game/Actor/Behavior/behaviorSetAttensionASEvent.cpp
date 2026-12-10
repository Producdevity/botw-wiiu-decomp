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

} // namespace uking::behavior
