// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAirWallCollisionSpecify.h"

namespace uking::behavior {

void AirWallCollisionSpecify::enter() {
#if BOTW_GUEST_LAYOUT
    mCollisionType = 3;
    botw::abi::tail_call<void>(0x029ad7ccu, this);
#endif
}

void AirWallCollisionSpecify::loadParams() {
#if BOTW_GUEST_LAYOUT
    callParamLookup(&mAirWallCollision, 0x030ff84cu, "AirWallCollision");
#endif
}

BOTW_EXPORT(0x029ad8fc, &AirWallCollisionSpecify::enter);
BOTW_EXPORT(0x029ad90c, &AirWallCollisionSpecify::loadParams);

AirWallCollisionSpecify* AirWallCollisionSpecify::construct(AirWallCollisionSpecify* self,
                                                            const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<AirWallCollisionSpecify*>(
            kOperatorNew, static_cast<u32>(sizeof(AirWallCollisionSpecify)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x101788fcu);
        self->mDelegate.mVtable = gptr<const void>::from_raw(0x101788c8u);
        self->mDelegate.mObject = gptr<AirWallCollisionSpecify>(self);
        self->mDelegate.mSlot = 0;
        self->mDelegate.mState = -1;
        self->mDelegate.mFn = gptr<const void>::from_raw(0x029ad94cu);
        self->mCollisionType = 3;
        self->mAirWallCollision = gptr<const be<u32>>::from_raw(0u);
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029ad6e8, &AirWallCollisionSpecify::construct);

} // namespace uking::behavior
