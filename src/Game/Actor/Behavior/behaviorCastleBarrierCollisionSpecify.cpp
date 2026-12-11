// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorCastleBarrierCollisionSpecify.h"

namespace uking::behavior {

bool CastleBarrierCollisionSpecify::init_(sead::Heap*) {
    mCallbackSlot = 0;
    mCallbackState = -1;
#if BOTW_GUEST_LAYOUT
    mCallbackFn = gptr<const void>::from_raw(0x029b3220u);
#endif
    return true;
}

BOTW_EXPORT(0x029b314c, &CastleBarrierCollisionSpecify::init_);

CastleBarrierCollisionSpecify*
CastleBarrierCollisionSpecify::construct(CastleBarrierCollisionSpecify* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<CastleBarrierCollisionSpecify*>(
            kOperatorNew, static_cast<u32>(sizeof(CastleBarrierCollisionSpecify)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x10179c10u);
        self->mCallbackVtable = gptr<const void>::from_raw(0x10179bf0u);
        self->mCallbackObject = gptr<CastleBarrierCollisionSpecify>(self);
        self->mCallbackSlot = 0;
        self->mCallbackState = -1;
        self->mCallbackFn = gptr<const void>::from_raw(0x029b3220u);
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029b3078, &CastleBarrierCollisionSpecify::construct);

} // namespace uking::behavior
