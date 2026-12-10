// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorNoSensorBombLandNoise.h"

namespace uking::behavior {

void NoSensorBombLandNoise::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c9218u, this);
    mHasEmitted = 0;
    mDelayTimer = static_cast<f32>(static_cast<s32>(*mDelayFramesParam));
#endif
}

BOTW_EXPORT(0x029c8d90, &NoSensorBombLandNoise::enter);

NoSensorBombLandNoise* NoSensorBombLandNoise::construct(NoSensorBombLandNoise* self,
                                                        const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<NoSensorBombLandNoise*>(
            kOperatorNew, static_cast<u32>(sizeof(NoSensorBombLandNoise)));
    if (self) {
        botw::abi::call<void>(0x029c9130u, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017e238u);
        auto* slot = &self->mDelayFramesParam;
        if (!slot)
            slot = botw::abi::call<gptr<const be<s32>>*>(kOperatorNew, 12u);
        if (slot) {
            self->mDelayFramesParam = gptr<const be<s32>>::from_raw(0u);
            self->mState24 = 0u;
            self->mState28 = 0u;
        }
        self->mDelayTimer = 0.0f;
        self->mTimer30 = 0.0f;
        self->mFlag34 = 0;
        self->mHasEmitted = 0;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029c8cd0, &NoSensorBombLandNoise::construct);

} // namespace uking::behavior
