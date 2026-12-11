// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetReceivedImpulseRate.h"

namespace uking::behavior {

SetReceivedImpulseRate* SetReceivedImpulseRate::construct(SetReceivedImpulseRate* self,
                                                          const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<SetReceivedImpulseRate*>(
            kOperatorNew, static_cast<u32>(sizeof(SetReceivedImpulseRate)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x10181fc4u);
        self->mRateParam = gptr<const be<f32>>::from_raw(0u);
        self->mDelegate.mVtable = gptr<const void>::from_raw(0x10181f98u);
        self->mDelegate.mObject = gptr<SetReceivedImpulseRate>(self);
        self->mDelegate.mSlot = 0;
        self->mDelegate.mState = -1;
        self->mDelegate.mFn = gptr<const void>::from_raw(0x029d948cu);
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029d929c, &SetReceivedImpulseRate::construct);

} // namespace uking::behavior
