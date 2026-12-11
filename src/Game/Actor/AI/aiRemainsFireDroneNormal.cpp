// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainsFireDroneNormal.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct DroneSearchLightView {
    BOTW_PAD(0x0, 0x1c4);
    gptr<void> mSub1C4;
};
BOTW_CHECK_OFFSET(DroneSearchLightView, mSub1C4, 0x1c4);

struct DroneElemView {
    BOTW_PAD(0x0, 0x2c);
    be<u32> mVal2C;
    BOTW_PAD(0x30, 0x1c);
    be<u32> mVal4C;
};
BOTW_CHECK_OFFSET(DroneElemView, mVal2C, 0x2c);
BOTW_CHECK_OFFSET(DroneElemView, mVal4C, 0x4c);

struct DroneArrayHolderView {
    BOTW_PAD(0x0, 0x240);
    be<u32> mCount;
    gptr<gptr<DroneElemView>> mBuf;
};
BOTW_CHECK_OFFSET(DroneArrayHolderView, mCount, 0x240);
BOTW_CHECK_OFFSET(DroneArrayHolderView, mBuf, 0x244);

struct DroneSub39CView {
    BOTW_PAD(0x0, 0x78);
    gptr<DroneArrayHolderView> mHolder;
};
BOTW_CHECK_OFFSET(DroneSub39CView, mHolder, 0x78);

struct DroneActorView {
    BOTW_PAD(0x0, 0x38c);
    gptr<DroneSearchLightView> mSearchLight;
    BOTW_PAD(0x390, 0x4);
    gptr<void> mSub394;
    BOTW_PAD(0x398, 0x4);
    gptr<DroneSub39CView> mSub39C;
    gptr<void> mSub3A0;
};
BOTW_CHECK_OFFSET(DroneActorView, mSearchLight, 0x38c);
BOTW_CHECK_OFFSET(DroneActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(DroneActorView, mSub39C, 0x39c);
BOTW_CHECK_OFFSET(DroneActorView, mSub3A0, 0x3a0);

struct DroneLightArg {
    be<u32> mVtbl;
    be<f32> mF04;
    be<f32> mF08;
    be<f32> mF0C;
    be<f32> mF10;
    be<f32> mF14;
    be<f32> mF18;
    be<f32> mF1C;
    be<f32> mF20;
    be<f32> mF24;
    be<f32> mF28;
    be<f32> mF2C;
    be<f32> mF30;
    be<f32> mF34;
    be<f32> mF38;
    u8 mFlag3C;
    u8 mPad3D[3];
    be<f32> mF40;
    be<f32> mF44;
};
BOTW_CHECK_SIZE(DroneLightArg, 0x48);

} // namespace

void RemainsFireDroneNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<DroneActorView*>(rawPtr(mActor));
    mFlag166 = 0u;
    if (mFlag165 == 0u) {
        botw::abi::call<void>(0x0285f248u, this);
    } else {
        botw::abi::call<void>(0x02510968u, this, 0.0f);
        botw::abi::call<void>(0x02511338u, this);
    }

    auto* search_light = rawPtr(actor->mSearchLight);
    if (search_light != nullptr) {
        botw::abi::call<void>(0x0317f700u, search_light, 0u);

        botw::GuestLocal<DroneLightArg> arg;
        arg->mVtbl = 0x101484acu;
        arg->mF04 = 0.0f;
        arg->mF08 = 0.0f;
        arg->mF0C = 0.0f;
        arg->mF10 = 0.0f;
        arg->mF14 = 0.0f;
        arg->mF18 = 0.0f;
        arg->mF1C = 0.0f;
        arg->mF20 = 0.0f;
        arg->mF24 = 0.0f;
        arg->mF28 = 0.0f;
        arg->mF2C = 0.0f;
        arg->mF30 = 0.0f;
        arg->mF34 = 0.0f;
        arg->mF38 = -1.0f;
        arg->mFlag3C = 0u;
        arg->mF40 = 0.0f;
        arg->mF44 = 0.0f;

        if (rawPtr(search_light->mSub1C4) != nullptr)
            virtualCall<void>(rawPtr(search_light->mSub1C4), 0x38u, 4u, arg.ptr());

        const f32 radius = *rawPtr(mLightRadius_m);
        const f32 neg_len = -static_cast<f32>(*rawPtr(mLightLength_m));
        arg->mF04 = radius;
        arg->mF0C = neg_len;
        arg->mF10 = neg_len;
        arg->mF18 = neg_len;
        botw::abi::call<void>(0x0317d0b4u, search_light, arg.ptr(), 0u);
    }

    mVal210 = 0.0f;
    botw::abi::call<void>(0x03798804u, rawPtr(mActor), static_cast<u32>(mVal200));
    mFlag164 = 0u;
    botw::abi::call<void>(0x0285f330u, this);
    botw::abi::call<void>(0x02c19b48u, rawPtr(mActor));
    void* res = botw::abi::call<void*>(0x02c199c0u, rawPtr(mActor));

    auto* holder =
        rawPtr(rawPtr(reinterpret_cast<DroneActorView*>(rawPtr(mActor))->mSub39C)->mHolder);
    const auto* e0 = rawPtr(rawPtr(holder->mBuf)[static_cast<u32>(holder->mCount) > 8u ? 8u : 0u]);
    const u32 elem_val_a = e0->mVal2C;
    const auto* e1 = rawPtr(rawPtr(holder->mBuf)[static_cast<u32>(holder->mCount) > 8u ? 8u : 0u]);
    const u32 elem_val_b = e1->mVal4C;
    botw::abi::call<void>(0x02c14f90u, res, 0x2000u, 17u, elem_val_a, elem_val_b, 0u, 1u, -1, 0u,
                          1u, -1, 0.0f);

    botw::GuestLocal<sead::SafeString> mat_name(rodataStr<0x101486a8u>("MaterialDefault"));
    botw::abi::call<void>(0x0370dcf8u, rawPtr(actor->mSub394), mat_name.ptr(), 0u, 0u, 1u, -1.0f,
                          -1.0f);

    auto* sub3a0 = rawPtr(reinterpret_cast<DroneActorView*>(rawPtr(mActor))->mSub3A0);
    botw::GuestLocal<be<u32>> key(2u);
    void* mgr = botw::global_at<gptr<void>, 0x1047c3d8u>();
    void* val = botw::abi::call<void*>(0x037fffe4u, mgr, 0u, key.ptr());
    if (sub3a0 != nullptr)
        botw::abi::call<void>(0x034c44a4u, sub3a0, val);
}

void RemainsFireDroneNormal::loadParams_() {
    botw::abi::call<void>(0x025117bcu, this); // base::loadParams_
    getStaticParam(&mLightLengthOffset_s, "LightLengthOffset");
    getStaticParam(&mAdjustRadius_s, "AdjustRadius");
    getMapUnitParam(&mSearchLightType_m, "SearchLightType");
    getMapUnitParam(&mLightRadius_m, "LightRadius");
    getMapUnitParam(&mLightLength_m, "LightLength");
    getAITreeVariable(&mTargetSpeed_a, "TargetSpeed");
}

bool RemainsFireDroneNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d754u, 0x1048d750u, 0x1014848cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486e8cu, 0x10486e90u, 0x10148414u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10148404u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101483f4u>>(type);
}

BOTW_EXPORT(0x0285f424, &RemainsFireDroneNormal::enter_);
BOTW_EXPORT(0x02860d50, &RemainsFireDroneNormal::loadParams_);

BOTW_EXPORT(0x02861474, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028615c4, &RemainsFireDroneNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
