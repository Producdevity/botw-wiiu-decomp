// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAwnHearingParamChange.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorAwarenessView {
    BOTW_PAD(0x00, 0x38c);
    gptr<void> mAwareness;
};
BOTW_CHECK_OFFSET(ActorAwarenessView, mAwareness, 0x38c);
#endif
} // namespace

void AwnHearingParamChange::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorAwarenessView*>(static_cast<const void*>(mActor));
    if (auto* awareness = static_cast<void*>(actor->mAwareness))
        botw::abi::tail_call<void>(0x0317d0b4u, awareness, &mHearingParam, 1u);
#endif
}

BOTW_EXPORT(0x029b028c, &AwnHearingParamChange::leave);

AwnHearingParamChange* AwnHearingParamChange::construct(AwnHearingParamChange* self,
                                                        const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<AwnHearingParamChange*>(
            kOperatorNew, static_cast<u32>(sizeof(AwnHearingParamChange)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x10179214u);
        self->mParam0 = gptr<void>::from_raw(0u);
        self->mParam1 = gptr<void>::from_raw(0u);
        auto* hearing = &self->mHearing;
        if (!hearing)
            hearing = botw::abi::call<HearingParam*>(kOperatorNew, 28u);
        if (hearing) {
            hearing->mVtable = 0x101791c0u;
            for (s32 i = 0; i < 6; ++i)
                hearing->mValues[i] = 0.0f;
        }
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029b00d4, &AwnHearingParamChange::construct);

} // namespace uking::behavior
