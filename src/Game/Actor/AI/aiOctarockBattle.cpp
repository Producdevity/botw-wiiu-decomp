// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOctarockBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void OctarockBattle::loadParams_() {
    botw::abi::call<void>(0x0289d7ecu, this); // uking::ai::ShootingEnemyBattle::loadParams_
    getStaticParam(&mActorDisplayRadius_s, "ActorDisplayRadius");
    getStaticParam(&mAttackDistMin_s, "AttackDistMin");
    getStaticParam(&mIsAttackOnlyOutScreen_s, "IsAttackOnlyOutScreen");
    getStaticParam(&mIsHideMode_s, "IsHideMode");
    getStaticParam(&mIsFirstAttackIntervalZero_s, "IsFirstAttackIntervalZero");
    getStaticParam(&mIsLostAttack_s, "IsLostAttack");
    getStaticParam(&mShootActorKey_s, "ShootActorKey");
    getStaticParam(&mVacuumPartsKey_s, "VacuumPartsKey");
}

BOTW_EXPORT(0x027d7934, &OctarockBattle::loadParams_);

BOTW_EXPORT(0x027d7360, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0289d3e0u>);
BOTW_EXPORT(0x027d8694, &aiHandlePendingChildChange);

} // namespace uking::ai
