// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorNoSensorBombLandNoise.h"
#include "math/seadVector.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorVelView {
    BOTW_PAD(0x00, 0x25c);
    sead::Vector3f mVelocity;
};
BOTW_CHECK_OFFSET(ActorVelView, mVelocity, 0x25c);
#endif
} // namespace

void NoSensorBombLandNoise::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c9218u, this);
    mHasEmitted = 0;
    mDelayTimer = static_cast<f32>(static_cast<s32>(*mDelayFramesParam));
#endif
}

void NoSensorBombLandNoise::calc() {
#if BOTW_GUEST_LAYOUT
    u8 grounded = 1u;
    if (botw::abi::call<s32>(0x02c1b6c0u, static_cast<void*>(mActor), 0) == 0 &&
        botw::abi::call<s32>(0x02c1b5c4u, static_cast<void*>(mActor), 0) == 0) {
        grounded = 0u;
    }

    const u8 landed = (grounded != 0u && mFlag34 == 0u) ? 1u : 0u;
    mHasEmitted = landed;

    if (static_cast<f32>(mDelayTimer) > 0.0f) {
        botw::abi::call<void>(0x0379241cu, &mDelayTimer, -1.0f);
        botw::abi::call<void>(0x029c9224u, this);
        mFlag34 = grounded;
        return;
    }

    const auto* actor = reinterpret_cast<const ActorVelView*>(static_cast<const void*>(mActor));
    botw::GuestLocal<sead::Vector3f> vel;
    *vel = actor->mVelocity;

    if (landed != 0u) {
        botw::abi::call<void>(0x029c9284u, this);
        botw::abi::call<void>(0x029c9224u, this);
    } else if (grounded == 0u) {
        botw::abi::call<void>(0x029c9218u, this);
        botw::abi::call<void>(0x029c9224u, this);
    } else {
        const f32 speed = botw::abi::call<f32>(0x03c6fcf0u, vel.ptr());
        const auto* threshold_ptr = botw::guest_to_host<const be<f32>>(static_cast<u32>(mState28));
        if (speed > static_cast<f32>(*threshold_ptr))
            botw::abi::call<void>(0x029c9284u, this);
        else
            botw::abi::call<void>(0x029c9218u, this);
        botw::abi::call<void>(0x029c9224u, this);
    }

    mFlag34 = grounded;
#endif
}

BOTW_EXPORT(0x029c8d90, &NoSensorBombLandNoise::enter);
BOTW_EXPORT(0x029c8df4, &NoSensorBombLandNoise::calc);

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
