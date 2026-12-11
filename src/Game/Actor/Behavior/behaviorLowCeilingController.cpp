// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorLowCeilingController.h"

namespace uking::behavior {

bool LowCeilingController::init_(sead::Heap*) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c4b4cu, this);
#endif
    return true;
}

void LowCeilingController::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x029c4bc8u, this, 0);
#endif
}

void LowCeilingController::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x029c4bc8u, this, 0);
#endif
}

BOTW_EXPORT(0x029c4ba4, &LowCeilingController::init_);
BOTW_EXPORT(0x029c4c5c, &LowCeilingController::enter);
BOTW_EXPORT(0x029c4e74, &LowCeilingController::leave);

LowCeilingController* LowCeilingController::construct(LowCeilingController* self,
                                                      const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<LowCeilingController*>(
            kOperatorNew, static_cast<u32>(sizeof(LowCeilingController)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017d6d0u);
        self->mChangeFrame = gptr<const be<f32>>::from_raw(0u);
        self->mReverseFrame = gptr<const be<f32>>::from_raw(0u);
        self->mShapeName.mStringTop = gptr<const char>::from_raw(0x10263a00u);
        self->mShapeName.mVtable = gptr<const void>::from_raw(0x10263910u);
        self->mState24 = 0u;
        self->mShapeIdx = -1;
        self->mTimer = 0.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029c4a68, &LowCeilingController::construct);

} // namespace uking::behavior
