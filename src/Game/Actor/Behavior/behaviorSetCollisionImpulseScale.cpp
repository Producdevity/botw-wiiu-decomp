// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetCollisionImpulseScale.h"

namespace uking::behavior {

void SetCollisionImpulseScale::enter() {
#if BOTW_GUEST_LAYOUT
    if (auto* ctrl = botw::abi::call<void*>(0x037966a8u, static_cast<void*>(mActor))) {
        mSavedScale = botw::abi::call<f32>(0x0344ec40u, ctrl);
        botw::abi::call<void>(0x0344eb70u, ctrl, static_cast<f32>(*mScaleParam));
    }
#endif
}

BOTW_EXPORT(0x029d4ad4, &SetCollisionImpulseScale::enter);

void SetCollisionImpulseScale::leave() {
#if BOTW_GUEST_LAYOUT
    if (auto* ctrl = botw::abi::call<void*>(0x037966a8u, static_cast<void*>(mActor)))
        botw::abi::call<void>(0x0344eb70u, ctrl, static_cast<f32>(mSavedScale));
#endif
}

BOTW_EXPORT(0x029d4b38, &SetCollisionImpulseScale::leave);

SetCollisionImpulseScale* SetCollisionImpulseScale::construct(SetCollisionImpulseScale* self,
                                                              const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<SetCollisionImpulseScale*>(
            kOperatorNew, static_cast<u32>(sizeof(SetCollisionImpulseScale)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x10180aacu);
        self->mScaleParam = gptr<const be<f32>>::from_raw(0u);
        self->mSavedScale = 1.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029d4a40, &SetCollisionImpulseScale::construct);

} // namespace uking::behavior
