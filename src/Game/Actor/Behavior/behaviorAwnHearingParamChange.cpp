// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAwnHearingParamChange.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct HearingObjView {
    BOTW_PAD(0x00, 0x38);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(HearingObjView, mVtable, 0x38);

struct AwarenessHearingView {
    BOTW_PAD(0x00, 0x1c8);
    gptr<HearingObjView> mHearingObj;
};
BOTW_CHECK_OFFSET(AwarenessHearingView, mHearingObj, 0x1c8);

struct HearingActorView {
    BOTW_PAD(0x00, 0x38c);
    gptr<AwarenessHearingView> mAwareness;
};
BOTW_CHECK_OFFSET(HearingActorView, mAwareness, 0x38c);
#endif
} // namespace

void AwnHearingParamChange::enter() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const HearingActorView*>(static_cast<void*>(mActor));
    auto* awareness = static_cast<AwarenessHearingView*>(actor->mAwareness);
    if (!awareness)
        return;
    auto* obj = static_cast<HearingObjView*>(awareness->mHearingObj);
    if (obj) {
        const u32 get_fn = static_cast<u32>(obj->mVtable[0x2cu / 4u]);
        botw::abi::call<void>(get_fn, obj, &mHearing);
    }
    botw::GuestLocal<HearingParam> tmp{};
    tmp->mVtable = 0x101791c0u;
    for (s32 i = 0; i < 6; ++i)
        tmp->mValues[i] = static_cast<f32>(mHearing.mValues[i]);
    const f32 notice = static_cast<f32>(*mParam0);
    if (!(notice < 0.0f))
        tmp->mValues[5] = notice;
    const f32 warn = static_cast<f32>(*mParam1);
    if (!(warn < 0.0f))
        tmp->mValues[4] = warn;
    botw::abi::call<void>(0x0317d0b4u, awareness, tmp.ptr(), 1u);
#endif
}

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
        self->mParam0 = gptr<const be<f32>>::from_raw(0u);
        self->mParam1 = gptr<const be<f32>>::from_raw(0u);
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

BOTW_EXPORT(0x029b01a4, &AwnHearingParamChange::enter);

} // namespace uking::behavior
