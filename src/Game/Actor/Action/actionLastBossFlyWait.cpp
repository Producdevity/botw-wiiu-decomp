// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossFlyWait.h"

#include "Game/Actor/Action/actionCommon.h"
#include <bit>
#include <cmath>

namespace uking::action {

namespace {

struct LastBossFlyActorView {
    BOTW_PAD(0x00, 0x214);
    be<f32> mPosY214{};
};
BOTW_CHECK_OFFSET(LastBossFlyActorView, mPosY214, 0x214);

} // namespace

void LastBossFlyWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (*reinterpret_cast<const u8*>(detail::ptrOf(mIsResetEndTime_d)) == 0 ||
        !(static_cast<f32>(mEndTimer48) > 0.0f)) {
        const f32 waveT =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(*detail::ptrOf(mTime_s))));
        mWaveElapsed44 = -1.0f;
        mWaveTimerInit40 = waveT;
        mWaveTimer3c = waveT;
        const f32 randRange = static_cast<f32>(*detail::ptrOf(mEndTimeRandRange_s));
        auto* rng =
            detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046c948u)));
        const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
        const f32 rf = std::bit_cast<f32>((r >> 9) | 0x3f800000u) - 1.0f;
        const f32 endT = std::fmaf(rf, randRange, static_cast<f32>(*detail::ptrOf(mEndTime_s)));
        mEndElapsed50 = -1.0f;
        mEndTimer48 = endT;
        mEndTimerInit4c = endT;
    }
    auto* actor = reinterpret_cast<LastBossFlyActorView*>(detail::ptrOf(mActor));
    mCounter5c = 0;
    mHalf58 = 0.5f;
    mBaseY54 = static_cast<f32>(actor->mPosY214) + static_cast<f32>(*detail::ptrOf(mBaseYOffset_s));
    detail::vcallAt<void>(&mWaitAS_s, 0x04, 0x1c);
    botw::abi::call<void>(0x037946f0u, this, mWaitAS_s.cstr(), 1u, 0u, 0u, -1.0f);
    if (!(static_cast<f32>(*detail::ptrOf(mEndTime_s)) > 0.0f)) {
        detail::setFinished(this);
    }
}

void LastBossFlyWait::loadParams_() {
    getStaticParam(&mDamageCounter_s, "DamageCounter");
    getStaticParam(&mAmplitude_s, "Amplitude");
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mMoveRate_s, "MoveRate");
    getStaticParam(&mEndTime_s, "EndTime");
    getStaticParam(&mEndTimeRandRange_s, "EndTimeRandRange");
    getStaticParam(&mBaseYOffset_s, "BaseYOffset");
    getStaticParam(&mIsChemicalOff_s, "IsChemicalOff");
    getStaticParam(&mWaitAS_s, "WaitAS");
    getDynamicParam(&mIsResetEndTime_d, "IsResetEndTime");
}

bool LastBossFlyWait::init_(sead::Heap* heap) { return true; }

bool LastBossFlyWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898d4u, 0x104898d8u, 0x10077598u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10077588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10077578u>>(type);
}

bool LastBossFlyWait::isChangeable() const { return true; }

void LastBossFlyWait::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344ae90u, res_1, detail::globalPtr(0x10549dd0u));
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x022d0ee4, &LastBossFlyWait::enter_);
BOTW_EXPORT(0x022d11f8, &LastBossFlyWait::leave_);
BOTW_EXPORT(0x022d1254, &LastBossFlyWait::loadParams_);

BOTW_EXPORT(0x022d0e88, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022d0edc, &LastBossFlyWait::init_);
BOTW_EXPORT(0x022d1a18, &LastBossFlyWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022d1ad4, &LastBossFlyWait::isChangeable);

} // namespace uking::action
