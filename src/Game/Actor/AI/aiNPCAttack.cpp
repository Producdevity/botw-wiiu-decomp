// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCAttack.h"

namespace uking::ai {

bool NPCAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce04u, 0x1048ce08u, 0x1012d268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012d258u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012d248u>>(type);
}

void NPCAttack::loadParams_() {
    getStaticParam(&mActionBaseTime_s, "ActionBaseTime");
    getStaticParam(&mActionTimePlay_s, "ActionTimePlay");
    getStaticParam(&mActionRate_s, "ActionRate");
    getStaticParam(&mAttackRate_s, "AttackRate");
    getStaticParam(&mAttackModeTime_s, "AttackModeTime");
    getStaticParam(&mGuardModeTime_s, "GuardModeTime");
    getStaticParam(&mEnemyChanceTime_s, "EnemyChanceTime");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mIsBattleStart_d, "IsBattleStart");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mEnemyLink_d, "EnemyLink");
}

BOTW_EXPORT(0x0278fba0, &NPCAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0278c884, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0278e954, &NPCAttack::loadParams_);

} // namespace uking::ai
