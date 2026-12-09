// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalEscapeAI.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AnimalEscapeAI::loadParams_() {
    botw::abi::call<void>(0x024da454u, this); // uking::ai::AnimalRndMove::loadParams_
    getStaticParam(&mNumTimesAllowStuck_s, "NumTimesAllowStuck");
    getStaticParam(&mContinueDistance_s, "ContinueDistance");
    getStaticParam(&mShouldEscapeDistance_s, "ShouldEscapeDistance");
    getStaticParam(&mShouldEscapeDistanceRand_s, "ShouldEscapeDistanceRand");
    getStaticParam(&mPenaltyScale_s, "PenaltyScale");
    getStaticParam(&mNavMeshRadiusScale_s, "NavMeshRadiusScale");
    getStaticParam(&mFramesStuckOnTerrainAction_s, "FramesStuckOnTerrainAction");
    getStaticParam(&mIsSendGoalPos_s, "IsSendGoalPos");
    getStaticParam(&mIsUseBeforeAction_s, "IsUseBeforeAction");
    getStaticParam(&mIsDynamicallyOffsetNavChar_s, "IsDynamicallyOffsetNavChar");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mIsUseTerritory_a, "IsUseTerritory");
}

bool AnimalEscapeAI::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024da3ecu, this, heap);
}

bool AnimalEscapeAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b2a8u, 0x1048b2a4u, 0x100c9c98u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b2a0u, 0x1048b29cu, 0x100c9c88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c9c78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c9c68u>>(type);
}

BOTW_EXPORT(0x024d3aac, &AnimalEscapeAI::loadParams_);

BOTW_EXPORT(0x024d1a78, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024da398u>);
BOTW_EXPORT(0x024d1acc, &AnimalEscapeAI::init_);
BOTW_EXPORT(0x024d47f4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024d483c, &AnimalEscapeAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
