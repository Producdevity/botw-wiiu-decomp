// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWizzrobeCircleMove.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void enter_CircleMoveTarget(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params);

void WizzrobeCircleMove::loadParams_() {
    botw::abi::call<void>(0x02549d1cu, this); // base::loadParams_
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mRadiusTimer_s, "RadiusTimer");
    getStaticParam(&mEndTimer_s, "EndTimer");
    getStaticParam(&mIsAttCentral_s, "IsAttCentral");
}

bool WizzrobeCircleMove::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02549d0cu, this, heap);
}

void WizzrobeCircleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    const f32 radius_timer = static_cast<f32>(static_cast<f64>(*mRadiusTimer_s));
    if (radius_timer > 0.0f) {
        mTimer = radius_timer;
        mTimerMax = radius_timer;
        mTimerState = -1.0f;
        mIsEndTimerMode = 0u;
        enter_CircleMoveTarget(this, params);
        return;
    }
    mIsEndTimerMode = 1u;
    const f32 end_timer = static_cast<f32>(static_cast<f64>(*mEndTimer_s));
    if (end_timer > 0.0f) {
        mTimerState = -1.0f;
        mTimer = end_timer;
        mTimerMax = end_timer;
        enter_CircleMoveTarget(this, params);
        return;
    }
    mTimerMax = 0.0f;
    mTimerState = 0.0f;
    mTimer = 0.0f;
    botw::abi::call<void>(0x030ea2ccu, this);
    enter_CircleMoveTarget(this, params);
}

void WizzrobeCircleMove::calc_() {
    botw::abi::call<void>(0x02549d14u, this);
    constexpr f32 kEps = 1.1920928955078125e-07f;

    if (mIsEndTimerMode != 0) {
        if (static_cast<f32>(mTimer) > kEps) {
            botw::abi::call<void>(0x037924b4u, &mTimer);
            if (static_cast<f32>(mTimer) > kEps)
                return;
        }
        void* child = vcallSelf<void*, 0xd4u>(this);
        if (virtualCall<u32>(child, 0x0cu, 5) != 0)
            botw::abi::call<void>(0x030ea2ccu, this);
        return;
    }

    botw::abi::call<void>(0x037924b4u, &mTimer);
    if (static_cast<f32>(mTimer) > kEps)
        return;

    mIsEndTimerMode = 1;
    const f32 endTimer = static_cast<f32>(*rawPtr(mEndTimer_s));
    if (endTimer > 0.0f) {
        mTimerMax = endTimer;
        mTimer = endTimer;
        mTimerState = -1.0f;
        return;
    }

    mTimerState = 0.0f;
    mTimerMax = 0.0f;
    mTimer = 0.0f;
    void* child = vcallSelf<void*, 0xd4u>(this);
    if (virtualCall<u32>(child, 0x0cu, 5) != 0)
        botw::abi::call<void>(0x030ea2ccu, this);
}

void WizzrobeCircleMove::leave_() { botw::abi::call<void>(0x02549d18u, this); }

BOTW_EXPORT(0x0297fabc, &WizzrobeCircleMove::loadParams_);

BOTW_EXPORT(0x0297f844, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02549cb8u>);
BOTW_EXPORT(0x0297f898, &WizzrobeCircleMove::init_);
BOTW_EXPORT(0x0297f89c, &WizzrobeCircleMove::enter_);
BOTW_EXPORT(0x0297f968, &WizzrobeCircleMove::calc_);
BOTW_EXPORT(0x0297fab8, &WizzrobeCircleMove::leave_);
BOTW_EXPORT(0x02980350, &aiHandlePendingChildChange);

} // namespace uking::ai
