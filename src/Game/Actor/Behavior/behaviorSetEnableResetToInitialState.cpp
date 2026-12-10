// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetEnableResetToInitialState.h"

namespace uking::behavior {

void SetEnableResetToInitialState::enter() {
    mResetTime = 30.0f;
    mCurrentTime = 30.0f;
    mExtraTime = -1.0f;
}

BOTW_EXPORT(0x029d5220, &SetEnableResetToInitialState::enter);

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
