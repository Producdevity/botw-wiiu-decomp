// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPreyRoot.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10139814u>;

} // namespace

bool PreyRoot::init_(sead::Heap* heap) {
    (void)heap;
    void* enemy = dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xE8u);
    fieldAt<gptr<void>>(this, 0xD4u) = enemy;
    return enemy != nullptr;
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
BOTW_EXPORT(0x027fc514, &PreyRoot::leave_);
BOTW_EXPORT(0x027fc594, &PreyRoot::loadParams_);
BOTW_EXPORT(0x027fdf60, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027fdfac, &PreyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
