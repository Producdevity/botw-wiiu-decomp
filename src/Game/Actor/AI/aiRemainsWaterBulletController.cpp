// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainsWaterBulletController.h"

namespace uking::ai {

bool RemainsWaterBulletController::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d774u, 0x1048d770u, 0x1014923cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101491c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101491b4u>>(type);
}

void RemainsWaterBulletController::loadParams_() {
    getStaticParam(&mInsideAreaRadius_s, "InsideAreaRadius");
    getStaticParam(&mFirstBulletTimer_s, "FirstBulletTimer");
    getStaticParam(&mSecondBulletTimer_s, "SecondBulletTimer");
    getStaticParam(&mNextBulletTimerSuccess_s, "NextBulletTimerSuccess");
    getStaticParam(&mNextBulletTimerFail_s, "NextBulletTimerFail");
    getStaticParam(&mChaseBulletNum_s, "ChaseBulletNum");
    getStaticParam(&mExplodeBulletNum_s, "ExplodeBulletNum");
    getStaticParam(&mChaseBulletActorName_s, "ChaseBulletActorName");
    getStaticParam(&mExplodeBulletActorName_s, "ExplodeBulletActorName");
    getStaticParam(&mInsideAreaCenter_s, "InsideAreaCenter");
    getStaticParam(&mInsideAreaWidth_s, "InsideAreaWidth");
    getAITreeVariable(&mRemainsWaterBattleInfo_a, "RemainsWaterBattleInfo");
}

BOTW_EXPORT(0x028684ac, &RemainsWaterBulletController::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02867ad4, &RemainsWaterBulletController::loadParams_);

} // namespace uking::ai
