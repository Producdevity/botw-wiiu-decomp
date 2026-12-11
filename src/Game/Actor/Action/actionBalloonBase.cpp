// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBalloonBase.h"

#include "Game/Actor/Action/actionCommon.h"
#include <cmath>

namespace uking::action {

namespace {

struct BalloonActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mRigidF4{};
    BOTW_PAD(0xf8, 0x10c);
    be<f32> mMtxColX{};
    BOTW_PAD(0x208, 0xc);
    be<f32> mMtxColY{};
    BOTW_PAD(0x218, 0xc);
    be<f32> mMtxColZ{};
    BOTW_PAD(0x228, 0x50);
    be<f32> mScale278{};
};
BOTW_CHECK_OFFSET(BalloonActorView, mRigidF4, 0xf4);
BOTW_CHECK_OFFSET(BalloonActorView, mMtxColX, 0x204);
BOTW_CHECK_OFFSET(BalloonActorView, mMtxColY, 0x214);
BOTW_CHECK_OFFSET(BalloonActorView, mMtxColZ, 0x224);
BOTW_CHECK_OFFSET(BalloonActorView, mScale278, 0x278);

} // namespace

void BalloonBase::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlag69 = *reinterpret_cast<const u8*>(detail::globalPtr(0x10463ec6u));
    botw::abi::call<void>(0x02101a28u, this, 0u);
    auto* actor = reinterpret_cast<BalloonActorView*>(detail::ptrOf(mActor));
    const f32 s = static_cast<f32>(actor->mScale278);
    mScale60 = static_cast<f32>(static_cast<f64>(s));
    mScaleAdj64 = std::fmaf(s - 1.0f, 0.30000001192092896f, 1.0f);
    mUpSpeed5c = static_cast<f32>(*detail::ptrOf(mUpLimitSpeed_s)) * 30.0f;
    if (auto* rigid = detail::ptrOf(actor->mRigidF4)) {
        mMass54 = botw::abi::call<f32>(0x0348cd20u, rigid);
    }
    mStartPos88.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mMtxColX)));
    mStartPos88.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mMtxColY)));
    mStartPos88.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mMtxColZ)));
    mState84 = -1.0f;
    const f32 bt =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(*detail::ptrOf(mBreakTimer_s))));
    mBreakTimer7c = bt;
    mBreakTimerInit80 = bt;
    botw::abi::call<void>(0x02101b3cu, this, 1u);
}

void BalloonBase::loadParams_() {
    getStaticParam(&mUpLimitSpeed_s, "UpLimitSpeed");
    getStaticParam(&mMaxAccel_s, "MaxAccel");
    getStaticParam(&mMassScale_s, "MassScale");
    getStaticParam(&mHeightLimit_s, "HeightLimit");
    getStaticParam(&mBreakTimer_s, "BreakTimer");
    getStaticParam(&mWindAccScale_s, "WindAccScale");
    getStaticParam(&mWindSpdScale_s, "WindSpdScale");
    getStaticParam(&mStayAccScale_s, "StayAccScale");
    getStaticParam(&mReturnStrengthFactor_s, "ReturnStrengthFactor");
    getStaticParam(&mRemainsHeightLimit_s, "RemainsHeightLimit");
    getStaticParam(&mIsChaseInitHeight_s, "IsChaseInitHeight");
    getStaticParam(&mReturnToOriginalPos_s, "ReturnToOriginalPos");
    getAITreeVariable(&mBalloonHungActorBaseProcID_a, "BalloonHungActorBaseProcID");
    getAITreeVariable(&mIsFlyingBalloon_a, "IsFlyingBalloon");
}

bool BalloonBase::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048784cu, 0x10487850u, 0x10021404u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100213e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100213d4u>>(type);
}

BOTW_EXPORT(0x02101b50, &BalloonBase::enter_);
BOTW_EXPORT(0x02102ec4, &BalloonBase::loadParams_);

BOTW_EXPORT(0x02103960, &BalloonBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
