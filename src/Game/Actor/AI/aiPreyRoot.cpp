// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPreyRoot.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10139814u>;

struct PreySub3B0View {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mFlags0C{};
};
BOTW_CHECK_OFFSET(PreySub3B0View, mFlags0C, 0x0c);

struct PreyActorView {
    BOTW_PAD(0x00, 0x54);
    be<u8> mField54{};
    BOTW_PAD(0x55, 0x0f);
    be<u32> mFlags64{};
    BOTW_PAD(0x68, 0x348);
    gptr<const PreySub3B0View> mSub3B0{};
    BOTW_PAD(0x3b4, 0x88);
    be<u32> mField43C{};
};
BOTW_CHECK_OFFSET(PreyActorView, mField54, 0x54);
BOTW_CHECK_OFFSET(PreyActorView, mFlags64, 0x64);
BOTW_CHECK_OFFSET(PreyActorView, mSub3B0, 0x3b0);
BOTW_CHECK_OFFSET(PreyActorView, mField43C, 0x43c);

struct PreyRootSubView {
    BOTW_PAD(0x00, 0x100);
    be<u32> mField100{};
};
BOTW_CHECK_OFFSET(PreyRootSubView, mField100, 0x100);

} // namespace

bool PreyRoot::init_(sead::Heap* heap) {
    (void)heap;
    void* enemy = dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xE8u);
    fieldAt<gptr<void>>(this, 0xD4u) = enemy;
    return enemy != nullptr;
}

void PreyRoot::calc_() {
    auto* actor = reinterpret_cast<PreyActorView*>(rawPtr(mActor));
    if ((static_cast<u32>(actor->mSub3B0->mFlags0C) & 0x800u) == 0u) {
        virtualCall<void>(this, 0x0cu, 39u);
    }
    if (auto* sub = virtualCall<PreyRootSubView*>(rawPtr(mActor), 0xe8u, 130u)) {
        if (static_cast<u8>(actor->mField54) != 3u &&
            (static_cast<u32>(actor->mFlags64) & 1u) == 0u &&
            static_cast<u32>(actor->mField43C) != 0u) {
            sub->mField100 = 512u;
        }
    }
    botw::abi::call<void>(0x027fb8f4u, this);
    botw::abi::call<void>(0x027fbcd4u, this);
    virtualCall<void>(this, 0x0cu, 40u);
    virtualCall<void>(this, 0x0cu, 42u);
    botw::abi::call<void>(0x027fc1b4u, this);
    botw::abi::call<void>(0x037924b4u, &mTimerFC);
    if (!(static_cast<f32>(mTimerFC) > 1.1920928955078125e-07f)) {
        if (!botw::abi::call<bool>(0x0339bd88u, actor)) {
            botw::abi::call<void>(0x02b72550u, actor);
            mTimerFC = 30.0f;
            mTimer104 = -1.0f;
            mTimer100 = 30.0f;
        }
    }
}

void PreyRoot::leave_() {
    void* enemy = rawPtr(fieldAt<gptr<void>>(this, 0xD4u));
    if (fieldAt<gptr<void>>(enemy, 0xC28u) == nullptr) {
        if (void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)))
            botw::abi::call<void>(0x0344eb70u, phys, 1.0f);
    }

    auto* self_bytes = static_cast<u8*>(static_cast<void*>(this));
    botw::abi::call<void>(0x0294f828u, rawPtr(mActor), self_bytes + 0x50u);
    botw::abi::call<void>(0x0294f828u, rawPtr(mActor), self_bytes + 0x90u);
    botw::abi::call<void>(0x0294f828u, rawPtr(mActor), self_bytes + 0x68u);
    botw::abi::call<void>(0x027fc504u, this);
}

void PreyRoot::loadParams_() {
    getStaticParam(&mAfterEscapeForceEndState_s, "AfterEscapeForceEndState");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mEscapeForceEndTime_s, "EscapeForceEndTime");
    getStaticParam(&mIsCheckFreeFall_s, "IsCheckFreeFall");
    getStaticParam(&mIsCheckStuckConsiderY_s, "IsCheckStuckConsiderY");
    getStaticParam(&mIsUseWeakForcePushOutside_s, "IsUseWeakForcePushOutside");
    getStaticParam(&mIsEnableEscapeForceEndCheck_s, "IsEnableEscapeForceEndCheck");
    getAITreeVariable(&mCreateDeadConditionType_a, "CreateDeadConditionType");
    getAITreeVariable(&mFramesStuckOnTerrain_a, "FramesStuckOnTerrain");
    getAITreeVariable(&mIsStuckOnTerrain_a, "IsStuckOnTerrain");
    getAITreeVariable(&mIsChangeableStateFreeFall_a, "IsChangeableStateFreeFall");
    getAITreeVariable(&mIsUseTerritory_a, "IsUseTerritory");
}

bool PreyRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb18u, 0x1048bb1cu, 0x1013975cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013974cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013973cu>>(type);
}

BOTW_EXPORT(0x027fb15c, &PreyRoot::init_);
BOTW_EXPORT(0x027fc3c8, &PreyRoot::calc_);
BOTW_EXPORT(0x027fc514, &PreyRoot::leave_);
BOTW_EXPORT(0x027fc594, &PreyRoot::loadParams_);
BOTW_EXPORT(0x027fdf60, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027fdfac, &PreyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
