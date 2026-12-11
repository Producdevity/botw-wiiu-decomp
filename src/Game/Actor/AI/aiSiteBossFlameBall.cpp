// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossFlameBall.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct FlameBallSub3A0View {
    BOTW_PAD(0x00, 0xd8);
    be<u32> mMaskD8{};
    be<u32> mMaskDC{};
};
BOTW_CHECK_OFFSET(FlameBallSub3A0View, mMaskD8, 0xd8);
BOTW_CHECK_OFFSET(FlameBallSub3A0View, mMaskDC, 0xdc);

struct FlameBallActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mPhysics{};
    BOTW_PAD(0xf8, 0x2a8);
    gptr<const FlameBallSub3A0View> mSub3A0{};
};
BOTW_CHECK_OFFSET(FlameBallActorView, mPhysics, 0xf4);
BOTW_CHECK_OFFSET(FlameBallActorView, mSub3A0, 0x3a0);

struct SafeStringView {
    gptr<const char> mStringTop{};
    gptr<const void> mVtbl{};
};
BOTW_CHECK_SIZE(SafeStringView, 0x08);

} // namespace

void SiteBossFlameBall::loadParams_() {
    botw::abi::call<void>(0x02640d0cu, this); // uking::ai::GanonFlameBall::loadParams_
    getStaticParam(&mChemicalIndex_s, "ChemicalIndex");
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mMoveOffset_s, "MoveOffset");
    getStaticParam(&mCountOffset_s, "CountOffset");
    getStaticParam(&mIsInfluence_s, "IsInfluence");
    getMapUnitParam(&mCount_m, "Count");
    getMapUnitParam(&mPosOffset_m, "PosOffset");
}

bool SiteBossFlameBall::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0263e43cu, this, heap);
}

void SiteBossFlameBall::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0263e6fcu, this, params);
    mFlag134 = 0u;
    mFlag135 = 1u;
    mDelayTimer = static_cast<f32>(*mCountOffset_s) * static_cast<f32>(static_cast<s32>(*mCount_m));
    mMaxTimer = 10.0f;

    auto* actor = reinterpret_cast<const FlameBallActorView*>(rawPtr(mActor));
    const FlameBallSub3A0View* sub = rawPtr(actor->mSub3A0);
    if (void* phys = rawPtr(actor->mPhysics)) {
        if (sub) {
            botw::GuestLocal<be<u32>> layer(19u);
            botw::abi::call<void>(0x034875c8u, phys, layer.ptr(), static_cast<u32>(sub->mMaskD8));
        }
    }

    auto set_body_layer = [&](const char* body_name) {
        void* act = rawPtr(mActor);
        auto* tag = botw::abi::call<SafeStringView*>(0x02c1960cu);
        virtualCall<void>(tag, 0x04u, 2u);
        if (void* body =
                botw::abi::call<void*>(0x037a7f44u, act, rawPtr(tag->mStringTop), body_name)) {
            if (sub) {
                botw::GuestLocal<be<u32>> layer(53u);
                botw::abi::call<void>(0x034875c8u, body, layer.ptr(),
                                      static_cast<u32>(sub->mMaskDC));
            }
        }
    };
    set_body_layer(rodataStr<0x1015576cu>("AtkBody"));
    set_body_layer(rodataStr<0x10155774u>("RigidBody_0"));
}

void SiteBossFlameBall::leave_() { botw::abi::call<void>(0x02640d08u, this); }

bool SiteBossFlameBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dac0u, 0x1048dac4u, 0x1015574cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488fc8u, 0x1048c144u, 0x1015573cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015572cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015571cu>>(type);
}

BOTW_EXPORT(0x028b1a38, &SiteBossFlameBall::loadParams_);

BOTW_EXPORT(0x028b16d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0263e390u>);
BOTW_EXPORT(0x028b1728, &SiteBossFlameBall::init_);
BOTW_EXPORT(0x028b172c, &SiteBossFlameBall::enter_);
BOTW_EXPORT(0x028b1a34, &SiteBossFlameBall::leave_);
BOTW_EXPORT(0x028b2674, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028b2810, &SiteBossFlameBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
