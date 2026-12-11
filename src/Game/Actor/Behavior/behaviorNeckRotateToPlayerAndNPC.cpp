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

NeckRotateToPlayerAndNPC* NeckRotateToPlayerAndNPC::construct(NeckRotateToPlayerAndNPC* self,
                                                              const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<NeckRotateToPlayerAndNPC*>(
            kOperatorNew, static_cast<u32>(sizeof(NeckRotateToPlayerAndNPC)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017df84u);
        self->mIntervalParam = gptr<const be<s32>>::from_raw(0u);
        self->mParam18 = gptr<void>::from_raw(0u);
        self->mParam1c = gptr<void>::from_raw(0u);
        self->mParam20 = gptr<void>::from_raw(0u);
        botw::abi::call<void>(0x0378dca0u, &self->mTargetHandle);
        self->mTimerA = 0.0f;
        self->mTimerB = 0.0f;
        self->mTimerC = 0.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029c7a90, &NeckRotateToPlayerAndNPC::construct);

} // namespace uking::behavior
