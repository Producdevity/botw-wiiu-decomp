// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetReceivedImpulseRate.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ImpulseActorView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0x620);
    gptr<void> mImpulseCallback;
};
BOTW_CHECK_OFFSET(ImpulseActorView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(ImpulseActorView, mImpulseCallback, 0x70c);
#endif
} // namespace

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

bool SetReceivedImpulseRate::init_() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ImpulseActorView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x10485ce0u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10485ce4u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10181f70u;
    }
    if (!actor)
        return false;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
        return false;
    actor->mImpulseCallback = &mDelegate;
    return true;
#else
    return false;
#endif
}

BOTW_EXPORT(0x029d929c, &SetReceivedImpulseRate::construct);
BOTW_EXPORT(0x029d938c, &SetReceivedImpulseRate::init_);

} // namespace uking::behavior
