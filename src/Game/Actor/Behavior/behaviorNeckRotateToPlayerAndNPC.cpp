// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorNeckRotateToPlayerAndNPC.h"

namespace uking::behavior {

void NeckRotateToPlayerAndNPC::destroy(NeckRotateToPlayerAndNPC* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, &self->mTargetHandle);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void NeckRotateToPlayerAndNPC::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x02950880u, static_cast<void*>(mActor));
#endif
}

BOTW_EXPORT(0x029c7b68, &NeckRotateToPlayerAndNPC::destroy);
BOTW_EXPORT(0x029c8364, &NeckRotateToPlayerAndNPC::leave);

void NeckRotateToPlayerAndNPC::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c7bc0u, this);
    const f32 interval = static_cast<f32>(static_cast<s32>(*mIntervalParam));
    mTimerA = interval;
    mTimerB = interval;
    mTimerC = -1.0f;
#endif
}

BOTW_EXPORT(0x029c8118, &NeckRotateToPlayerAndNPC::enter);

} // namespace uking::behavior
