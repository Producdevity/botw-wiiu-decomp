// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalEnemyRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void StalEnemyRoot::loadParams_() {
    getStaticParam(&mDeadCount_s, "DeadCount");
    getStaticParam(&mSearchFrame_s, "SearchFrame");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mOutOfWaterOffset_s, "OutOfWaterOffset");
    getStaticParam(&mDeadCheckFrame_s, "DeadCheckFrame");
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mSmallSpreadDist_s, "SmallSpreadDist");
    getStaticParam(&mSearchDistXZ_s, "SearchDistXZ");
    getStaticParam(&mSearchDistY_s, "SearchDistY");
    getStaticParam(&mFallHeight_s, "FallHeight");
    getMapUnitParam(&mIsCreateStalPart_m, "IsCreateStalPart");
    getAITreeVariable(&mIsStopFallCheck_a, "IsStopFallCheck");
    getAITreeVariable(&mStalEnemyUnit_a, "StalEnemyUnit");
}

bool StalEnemyRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc38u, 0x1048dc3cu, 0x1015d5b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015d5a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015d594u>>(type);
}

BOTW_EXPORT(0x028f4e24, &StalEnemyRoot::loadParams_);

BOTW_EXPORT(0x028f5fbc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028f6068, &StalEnemyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
