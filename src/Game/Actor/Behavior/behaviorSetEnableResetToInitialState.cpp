// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetEnableResetToInitialState.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorResetFlagView {
    BOTW_PAD(0x00, 0x4fc);
    gptr<be<u32>> mResetFlags;
};
BOTW_CHECK_OFFSET(ActorResetFlagView, mResetFlags, 0x4fc);
#endif
} // namespace

void SetEnableResetToInitialState::enter() {
    mResetTime = 30.0f;
    mCurrentTime = 30.0f;
    mExtraTime = -1.0f;
}

void SetEnableResetToInitialState::calc() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorResetFlagView*>(static_cast<const void*>(mActor));
    auto* flags = static_cast<be<u32>*>(actor->mResetFlags);
    if (!flags)
        return;

    constexpr f32 kEps = 1.1920928955078125e-07f;
    if (!(static_cast<f32>(mResetTime) > kEps))
        return;

    if (botw::abi::call<u32>(0x029d5240u, this) == 0u ||
        botw::abi::call<u32>(0x029d5274u, this) == 0u ||
        botw::abi::call<u32>(0x029d5304u, this) == 0u ||
        botw::abi::call<u32>(0x029d5368u, this) == 0u) {
        mCurrentTime = 30.0f;
        mExtraTime = -1.0f;
        mResetTime = 30.0f;
        return;
    }

    botw::abi::call<void>(0x03125264u, &mOwnerActor);
    if (static_cast<f32>(mResetTime) > kEps)
        return;

    botw::abi::call<void>(0x0379f010u, static_cast<void*>(mActor), 1u, 0u);
    *flags = static_cast<u32>(*flags) & ~(1u << 22);
#endif
}

BOTW_EXPORT(0x029d5220, &SetEnableResetToInitialState::enter);
BOTW_EXPORT(0x029d53e8, &SetEnableResetToInitialState::calc);

SetEnableResetToInitialState*
SetEnableResetToInitialState::construct(SetEnableResetToInitialState* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<SetEnableResetToInitialState*>(
            kOperatorNew, static_cast<u32>(sizeof(SetEnableResetToInitialState)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x10180d38u);
        self->mOwnerActor = self->mActor;
        self->mResetTime = 0.0f;
        self->mCurrentTime = 0.0f;
        self->mExtraTime = 0.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029d516c, &SetEnableResetToInitialState::construct);

} // namespace uking::behavior
