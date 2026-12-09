// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossIronBall.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossIronBall::loadParams_() {
    getStaticParam(&mIronBallWaitThunderTime_s, "IronBallWaitThunderTime");
    getStaticParam(&mChangeEndAnime_s, "ChangeEndAnime");
    getStaticParam(&mIronBallOffsetY_s, "IronBallOffsetY");
    getStaticParam(&mIronBallRadius_s, "IronBallRadius");
    getStaticParam(&mIronBallAngle_s, "IronBallAngle");
    getStaticParam(&mIronSummonLeftBoneName_s, "IronSummonLeftBoneName");
    getStaticParam(&mIronSummonRightBoneName_s, "IronSummonRightBoneName");
    getStaticParam(&mIronBallAngleOffset_s, "IronBallAngleOffset");
    getStaticParam(&mIsAfterAttack_s, "IsAfterAttack");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossIronBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d3f8u, 0x1048d3fcu, 0x1013f630u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013f620u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013f610u>>(type);
}

BOTW_EXPORT(0x0282665c, &PriestBossIronBall::loadParams_);

BOTW_EXPORT(0x028271d4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0282721c, &PriestBossIronBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
