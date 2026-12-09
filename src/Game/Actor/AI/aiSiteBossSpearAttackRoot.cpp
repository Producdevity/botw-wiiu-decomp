// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossSpearAttackRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SiteBossSpearAttackRoot::loadParams_() {
    getStaticParam(&mThrowSpearRate_s, "ThrowSpearRate");
    getStaticParam(&mBeamRate_s, "BeamRate");
    getStaticParam(&mIceBulletRate_s, "IceBulletRate");
    getStaticParam(&mSweepRateAtFar_s, "SweepRateAtFar");
    getStaticParam(&mSweepRateAtNear_s, "SweepRateAtNear");
    getStaticParam(&mReturnWaitCount_s, "ReturnWaitCount");
    getStaticParam(&mBeamPatternChangeHP_s, "BeamPatternChangeHP");
    getStaticParam(&mFarDistanceAttackRange_s, "FarDistanceAttackRange");
    getStaticParam(&mNearDistanceAttackRange_s, "NearDistanceAttackRange");
    getStaticParam(&mVerticalAttackRange_s, "VerticalAttackRange");
    getStaticParam(&mOnIceBlockHeight_s, "OnIceBlockHeight");
    getStaticParam(&mIsBowAimedCounterOn_s, "IsBowAimedCounterOn");
    getStaticParam(&mIsIceBulletOn_s, "IsIceBulletOn");
    getStaticParam(&mWarpAnchorFirstSuffix_s, "WarpAnchorFirstSuffix");
    getStaticParam(&mWarpAnchorAfterSuffix_s, "WarpAnchorAfterSuffix");
    getStaticParam(&mChaseDist_s, "ChaseDist");
    getStaticParam(&mChaseDistOffset_s, "ChaseDistOffset");
    getDynamicParam(&mIsAttackPatternFixed_d, "IsAttackPatternFixed");
}

bool SiteBossSpearAttackRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db64u, 0x1048db60u, 0x10159258u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10159248u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10159238u>>(type);
}

BOTW_EXPORT(0x028d2044, &SiteBossSpearAttackRoot::loadParams_);

BOTW_EXPORT(0x028d2ba4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028d2bec, &SiteBossSpearAttackRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
