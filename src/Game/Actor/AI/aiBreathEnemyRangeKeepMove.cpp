// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBreathEnemyRangeKeepMove.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void BreathEnemyRangeKeepMove::loadParams_() {
    botw::abi::call<void>(0x025daeccu, this); // uking::ai::EnemyRangeKeepMove::loadParams_
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mBreathSize_s, "BreathSize");
    getStaticParam(&mBreathName_s, "BreathName");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getStaticParam(&mLoopTime_s, "LoopTime");
    getStaticParam(&mBreathEndDist_s, "BreathEndDist");
    getStaticParam(&mBreathMinTime_s, "BreathMinTime");
}

bool BreathEnemyRangeKeepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b708u, 0x1048b704u, 0x100d7528u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b3d8u, 0x1048b3dcu, 0x100d7518u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d7508u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d74f8u>>(type);
}

BOTW_EXPORT(0x02530b50, &BreathEnemyRangeKeepMove::loadParams_);

BOTW_EXPORT(0x02531160, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02531210, &BreathEnemyRangeKeepMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
