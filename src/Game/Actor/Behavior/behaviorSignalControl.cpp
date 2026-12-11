// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSignalControl.h"

namespace uking::behavior {

void SignalControl::enter() {
#if BOTW_GUEST_LAYOUT
    if (static_cast<s32>(*mTiming) != 0)
        return;
    if (*mSignalOn != 0u)
        botw::abi::tail_call<void>(0x0339a080u, static_cast<void*>(mActor));
    else
        botw::abi::tail_call<void>(0x0339a0c4u, static_cast<void*>(mActor));
#endif
}

void SignalControl::leave() {
#if BOTW_GUEST_LAYOUT
    if (*mResetOnLeave == 0u)
        return;
    if (static_cast<s32>(*mTiming) != 0)
        return;
    if (*mSignalOn != 0u)
        botw::abi::tail_call<void>(0x0339a0c4u, static_cast<void*>(mActor));
    else
        botw::abi::tail_call<void>(0x0339a080u, static_cast<void*>(mActor));
#endif
}

BOTW_EXPORT(0x029db540, &SignalControl::enter);
BOTW_EXPORT(0x029db574, &SignalControl::leave);

} // namespace uking::behavior
