// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerShieldRideMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct ShieldRideParamView {
    BOTW_PAD(0x00, 0x0c);
    be<s32> mCount{};
    BOTW_PAD(0x10, 0x04);
    gptr<gptr<void>> mItems{};
};
BOTW_CHECK_OFFSET(ShieldRideParamView, mCount, 0x0c);
BOTW_CHECK_OFFSET(ShieldRideParamView, mItems, 0x14);

struct ShieldRideEffectView {
    BOTW_PAD(0x00, 0x6c);
    gptr<void> mEmitter{};
};
BOTW_CHECK_OFFSET(ShieldRideEffectView, mEmitter, 0x6c);

struct ShieldRideAnimArg {
    be<s32> mArg00{};
    be<s32> mArg04{};
    be<f32> mArg08{};
    be<f32> mArg0c{};
    be<s32> mArg10{};
    be<u8> mArg14{};
    BOTW_PAD(0x15, 3);
    be<s32> mArg18{};
    be<s32> mArg1c{};
    be<s32> mArg20{};
    be<s32> mArg24{};
    be<u8> mArg28{};
    BOTW_PAD(0x29, 3);
};
BOTW_CHECK_SIZE(ShieldRideAnimArg, 0x2c);

struct ShieldRideActorView {
    BOTW_PAD(0x00, 0x3a0);
    gptr<void> mParam3a0{};
    BOTW_PAD(0x3a4, 0x49c);
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x780);
    be<u8> mFlagFc4{};
    BOTW_PAD(0xfc5, 0x1387);
    u8 mSub234c[0x04]{};
};
BOTW_CHECK_OFFSET(ShieldRideActorView, mParam3a0, 0x3a0);
BOTW_CHECK_OFFSET(ShieldRideActorView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(ShieldRideActorView, mFlagFc4, 0xfc4);
BOTW_CHECK_OFFSET(ShieldRideActorView, mSub234c, 0x234c);

} // namespace

void PlayerShieldRideMove::leave_() {
    auto* p1 = reinterpret_cast<ShieldRideActorView*>(detail::ptrOf(mActor));
    p1->mFlagFc4 = 0;
    auto* p2 = reinterpret_cast<ShieldRideActorView*>(detail::ptrOf(mActor));
    auto* key = botw::abi::call<void*>(0x02c1960cu);
    if (auto* param =
            botw::abi::call<ShieldRideParamView*>(0x034bcbbcu, detail::ptrOf(p2->mParam3a0), key)) {
        void* item = (static_cast<s32>(param->mCount) != 0)
                         ? detail::ptrOf(*detail::ptrOf(param->mItems))
                         : nullptr;
        if (item) {
            botw::abi::call<void>(0x02c19bfcu, item);
        }
    }
    auto* p3 = reinterpret_cast<ShieldRideActorView*>(detail::ptrOf(mActor));
    p3->mFlags840 = static_cast<u32>(p3->mFlags840) & ~0x01000000u;
    auto* actor4 = detail::ptrOf(mActor);
    const u32 animIdx = botw::abi::call<u32>(0x02da588cu, actor4);
    botw::GuestLocal<ShieldRideAnimArg> arg;
    arg->mArg00 = 1;
    arg->mArg04 = 0;
    arg->mArg08 = 1.0f;
    arg->mArg0c = 1.0f;
    arg->mArg10 = -1;
    arg->mArg14 = 0;
    arg->mArg18 = 1;
    arg->mArg1c = 1;
    arg->mArg20 = 0;
    arg->mArg24 = 1;
    arg->mArg28 = 0;
    botw::abi::call<void>(0x0294cbccu, actor4, animIdx, arg.ptr());
    botw::abi::call<void>(0x02d976ecu, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), -1.0f);
    auto* eff = detail::vcallAt<ShieldRideEffectView*>(detail::ptrOf(mActor), 0xe8, 0x83c);
    botw::abi::call<void>(0x033628acu, detail::ptrOf(eff->mEmitter));
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x614) != 0) {
        auto* p5 = reinterpret_cast<ShieldRideActorView*>(detail::ptrOf(mActor));
        auto* proc = botw::abi::call<ksys::act::Actor*>(0x0378de50u, p5->mSub234c, 0u, 0u);
        if (auto* shield = dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x101d7630u>(proc)) {
            botw::abi::call<void>(0x0378a24cu, shield, 0u);
        }
    }
}

void PlayerShieldRideMove::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mContJumpSpeedF_s, "ContJumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mContJumpInterval_s, "ContJumpInterval");
    getStaticParam(&mShieldBreakHeight_s, "ShieldBreakHeight");
    getStaticParam(&mFinishSpeed_s, "FinishSpeed");
    getStaticParam(&mMaxJumpSpeed_s, "MaxJumpSpeed");
    getStaticParam(&mLandSEOnInAirFrame_s, "LandSEOnInAirFrame");
}

bool PlayerShieldRideMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fffcu, 0x1049109cu, 0x101d7670u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d7660u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d7620u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d7610u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d7600u>>(type);
}

bool PlayerShieldRideMove::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ccf584, &PlayerShieldRideMove::leave_);
BOTW_EXPORT(0x02ccfcfc, &PlayerShieldRideMove::isChangeable);
BOTW_EXPORT(0x02ccf740, &PlayerShieldRideMove::loadParams_);

BOTW_EXPORT(0x02ccfb68, &PlayerShieldRideMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ccfca8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
