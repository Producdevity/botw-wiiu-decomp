// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorAirWallMaterialSpecify.h"

namespace uking::behavior {

void AirWallMaterialSpecify::enter() {
#if BOTW_GUEST_LAYOUT
    mMaterialType = 3;
    botw::abi::tail_call<void>(0x029add28u, this);
#endif
}

BOTW_EXPORT(0x029addc0, &AirWallMaterialSpecify::enter);

AirWallMaterialSpecify* AirWallMaterialSpecify::construct(AirWallMaterialSpecify* self,
                                                          const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<AirWallMaterialSpecify*>(
            kOperatorNew, static_cast<u32>(sizeof(AirWallMaterialSpecify)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x101789f4u);
        self->mDelegate.mVtable = gptr<const void>::from_raw(0x101789c4u);
        self->mDelegate.mObject = gptr<AirWallMaterialSpecify>(self);
        self->mDelegate.mSlot = 0;
        self->mDelegate.mState = -1;
        self->mDelegate.mFn = gptr<const void>::from_raw(0x029addccu);
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029adc54, &AirWallMaterialSpecify::construct);

} // namespace uking::behavior
