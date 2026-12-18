// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorLynelGearAttackCollision.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
constexpr f32 kDefaultTimer = 20.0f;
constexpr f32 kInactiveTimer = -1.0f;
constexpr f32 kFloatEpsilon = 1.1920928955078125e-07f;
#endif
} // namespace

LynelGearAttackCollision* LynelGearAttackCollision::construct(LynelGearAttackCollision* self,
                                                              const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    using namespace uking::action::detail;
    if (!self) {
        self = botw::abi::call<LynelGearAttackCollision*>(
            0x0308e578u, static_cast<u32>(sizeof(LynelGearAttackCollision)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x030ff6a0u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1017d8f4u);
    for (s32 off = 0x14; off < 0x38; off += 4)
        writeField<u32>(self, off, 0u);
    self->mRigidBodyName.mStringTop = gptr<const char>::from_raw(0x10263a00u);
    self->mRigidBodyName.mVtable = gptr<const void>::from_raw(0x10263910u);
    self->mParam40 = 0.0f;
    self->mParam44 = 0.0f;
    self->mParam48 = 0.0f;
    self->mState = 0u;
    self->mActive = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void LynelGearAttackCollision::enter() {
    mState = 0u;
    mActive = 0;
    mParam40 = 20.0f;
    mParam48 = -1.0f;
    mParam44 = 20.0f;
}

void LynelGearAttackCollision::calc() {
#if BOTW_GUEST_LAYOUT
    using namespace uking::action::detail;
    const u32 is_paused = botw::abi::call<u32>(0x02b62774u);
    void* state_obj = vcallAt<void*>(mActor.get(), 0xe8, 0x41c);
    if (!state_obj) {
        if (is_paused != 0u)
            mActive = static_cast<u8>(mActive | 1u);
        else
            mActive = static_cast<u8>(mActive & ~1u);
        return;
    }

    u32 gear = readField<u8>(state_obj, 0x0f);
    if (gear == 0u)
        gear = readField<u8>(state_obj, 0x0d);

    auto is_gear_active = [&](u32 g) -> bool {
        if (g > 4u)
            return false;
        return static_cast<f32>(*mGearRates[g]) > 0.0f;
    };

    if (is_paused != 0u) {
        if ((mActive & 1u) == 0u) {
            botw::abi::call<void>(0x02c19c50u, mActor.get(), &mRigidBodyName);
            mActive = static_cast<u8>(mActive & ~2u);
            botw::abi::call<void>(0x029c538cu, this, 0.0f);
        }
        if (!is_gear_active(gear)) {
            mParam40 = kDefaultTimer;
            mParam44 = kDefaultTimer;
            mParam48 = kInactiveTimer;
        }
        mActive = static_cast<u8>(mActive | 1u);
        return;
    }

    if ((mActive & 1u) != 0u)
        botw::abi::call<void>(0x029c538cu, this, 1.0f);

    if (is_gear_active(gear)) {
        if ((mActive & 2u) != 0u) {
            if (gear != static_cast<u32>(mState)) {
                botw::GuestLocal<be<u32>> gear_arg(gear);
                botw::abi::call<void>(0x029c546cu, this, gear_arg.ptr());
            }
        } else if (static_cast<f32>(mParam40) <= kFloatEpsilon) {
            botw::abi::call<void>(0x02c19ac4u, mActor.get(), &mRigidBodyName, 0);
            botw::GuestLocal<be<u32>> gear_arg(gear);
            botw::abi::call<void>(0x029c546cu, this, gear_arg.ptr());
            mActive = static_cast<u8>(mActive | 2u);
        } else {
            botw::abi::call<void>(0x037924b4u, &mParam40);
        }
    } else if ((mActive & 2u) != 0u) {
        botw::abi::call<void>(0x02c19c50u, mActor.get(), &mRigidBodyName);
        mParam40 = kDefaultTimer;
        mParam44 = kDefaultTimer;
        mParam48 = kInactiveTimer;
        mActive = static_cast<u8>(mActive & ~2u);
    }

    mState = gear;
    mActive = static_cast<u8>(mActive & ~1u);
#endif
}

BOTW_EXPORT(0x029c5224, &LynelGearAttackCollision::construct);
BOTW_EXPORT(0x029c5360, &LynelGearAttackCollision::enter);
BOTW_EXPORT(0x029c56a4, &LynelGearAttackCollision::calc);

} // namespace uking::behavior
