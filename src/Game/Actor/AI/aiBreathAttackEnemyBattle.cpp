// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBreathAttackEnemyBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void BreathAttackEnemyBattle::loadParams_() {
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mAttackAngle_s, "AttackAngle");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mBreathSize_s, "BreathSize");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
    getStaticParam(&mGlobalNoAtkTime_s, "GlobalNoAtkTime");
    getStaticParam(&mIsEndAfterAttack_s, "IsEndAfterAttack");
    getStaticParam(&mIsDeleteBreath_s, "IsDeleteBreath");
    getStaticParam(&mBreathName_s, "BreathName");
    getStaticParam(&mIsUpdateNoticeState_s, "IsUpdateNoticeState");
}

bool BreathAttackEnemyBattle::init_(sead::Heap* heap) { return true; }

bool BreathAttackEnemyBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b6fcu, 0x1048b700u, 0x100d71a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d7198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d7188u>>(type);
}

BOTW_EXPORT(0x0252e858, &BreathAttackEnemyBattle::loadParams_);

BOTW_EXPORT(0x0252e008, &BreathAttackEnemyBattle::init_);
BOTW_EXPORT(0x0252f794, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0252f7dc, &BreathAttackEnemyBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
