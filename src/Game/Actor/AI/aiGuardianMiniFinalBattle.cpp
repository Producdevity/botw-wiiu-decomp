// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniFinalBattle.h"

namespace uking::ai {

void GuardianMiniFinalBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mASSlotRight_s, "ASSlotRight");
    getStaticParam(&mASSlotLeft_s, "ASSlotLeft");
    getStaticParam(&mASSlotBack_s, "ASSlotBack");
    getStaticParam(&mAttackHitNum_s, "AttackHitNum");
    getStaticParam(&mIsPreAttackMove_s, "IsPreAttackMove");
    getStaticParam(&mRotNeckRate_s, "RotNeckRate");
    getAITreeVariable(&mGuardianMiniChanceTimeState_a, "GuardianMiniChanceTimeState");
}

BOTW_EXPORT(0x0268abd4, &GuardianMiniFinalBattle::loadParams_);

} // namespace uking::ai
