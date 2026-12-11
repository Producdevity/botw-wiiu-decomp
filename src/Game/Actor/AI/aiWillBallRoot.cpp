// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWillBallRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct WillBallSub390View {
    BOTW_PAD(0x0, 0xac);
    be<s32> mModeAc;
};
BOTW_CHECK_OFFSET(WillBallSub390View, mModeAc, 0xac);

struct WillBallActorView {
    BOTW_PAD(0x0, 0x204);
    be<f32> x;
    BOTW_PAD(0x208, 0x0c);
    be<f32> y;
    BOTW_PAD(0x218, 0x0c);
    be<f32> z;
    BOTW_PAD(0x228, 0x13c);
    be<u32> mFlags364;
    BOTW_PAD(0x368, 0x28);
    gptr<WillBallSub390View> mSub390;
};
BOTW_CHECK_OFFSET(WillBallActorView, x, 0x204);
BOTW_CHECK_OFFSET(WillBallActorView, y, 0x214);
BOTW_CHECK_OFFSET(WillBallActorView, z, 0x224);
BOTW_CHECK_OFFSET(WillBallActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(WillBallActorView, mSub390, 0x390);

struct WillBallSensorView {
    BOTW_PAD(0x0, 0x114);
    be<f32> mFloat114;
};
BOTW_CHECK_OFFSET(WillBallSensorView, mFloat114, 0x114);

} // namespace

bool WillBallRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d40cu, 0x1048e2bcu, 0x10172b00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10172af0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10172ae0u>>(type);
}

bool WillBallRoot::init_(sead::Heap* heap) { return true; }

void WillBallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlagF8 = 0u;
    mFlagFa = 0u;

    mLinkC0.mFlag = 0u;
    botw::abi::call<void>(0x0378da14u, &mLinkC0);
    virtualCall<void>(&mLinkC0, 0x20u, 2u);

    mLink50.mFlag = 0u;
    botw::abi::call<void>(0x0378da14u, &mLink50);
    virtualCall<void>(&mLink50, 0x20u, 2u);

    auto* actor = reinterpret_cast<WillBallActorView*>(rawPtr(mActor));
    bool launched = false;
    if (static_cast<s32>(rawPtr(actor->mSub390)->mModeAc) == 6) {
        actor->mFlags364 = static_cast<u32>(actor->mFlags364) & ~0x02000000u;
        actor = reinterpret_cast<WillBallActorView*>(rawPtr(mActor));
        actor->mFlags364 = static_cast<u32>(actor->mFlags364) & ~0x01000000u;
        void* player = botw::abi::call<void*>(0x02b62ba8u);
        botw::abi::call<void>(0x0378dc60u, mLink44, player);
        if (botw::abi::call<u32>(0x0378da88u, mLink44) != 0u) {
            actor = reinterpret_cast<WillBallActorView*>(rawPtr(mActor));
            botw::GuestLocal<sead::Vector3f> pos;
            pos->x = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->x)));
            pos->y = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->y)));
            pos->z = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->z)));
            botw::abi::call<void>(0x02979ea8u, this, 0u, pos.ptr(),
                                  static_cast<s32>(*rawPtr(mCount_m)));
            launched = true;
        }
    }

    if (!launched)
        botw::abi::call<void>(0x0297a0d4u, this);

    if (auto* sensor = virtualCall<WillBallSensorView*>(rawPtr(mActor), 0xe8u, 96u))
        sensor->mFloat114 = 0.0f;

    mTimerF4 = static_cast<f32>(static_cast<s32>(*rawPtr(mMagneLightningTime_s)));
}

void WillBallRoot::leave_() {}

void WillBallRoot::loadParams_() {
    getStaticParam(&mMagneLightningTime_s, "MagneLightningTime");
    getStaticParam(&mMinimizedTime_s, "MinimizedTime");
    getStaticParam(&mImmidiateLightningXZ_s, "ImmidiateLightningXZ");
    getStaticParam(&mImmidiateLightningY_s, "ImmidiateLightningY");
    getStaticParam(&mImmidiateLightningXZTarget_s, "ImmidiateLightningXZTarget");
    getStaticParam(&mImmidiateLightningYTarget_s, "ImmidiateLightningYTarget");
    getStaticParam(&mLightningTimeMinimizeDist_s, "LightningTimeMinimizeDist");
    getStaticParam(&mIsExplode_s, "IsExplode");
    getMapUnitParam(&mCount_m, "Count");
}

BOTW_EXPORT(0x0297b368, &WillBallRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02979ea0, &WillBallRoot::init_);
BOTW_EXPORT(0x0297a0e4, &WillBallRoot::enter_);
BOTW_EXPORT(0x0297acd0, &WillBallRoot::leave_);
BOTW_EXPORT(0x0297acd4, &WillBallRoot::loadParams_);

} // namespace uking::ai
