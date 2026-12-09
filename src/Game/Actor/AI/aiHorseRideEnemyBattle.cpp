// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseRideEnemyBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void HorseRideEnemyBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackRadius_s, "AttackRadius");
}

bool HorseRideEnemyBattle::init_(sead::Heap* heap) { return true; }

void HorseRideEnemyBattle::leave_() { botw::abi::call<void>(0x02596e60u, this); }

bool HorseRideEnemyBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c61cu, 0x1048c620u, 0x1011144cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x1011142cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011141cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011140cu>>(type);
}

BOTW_EXPORT(0x026c4af4, &HorseRideEnemyBattle::loadParams_);

BOTW_EXPORT(0x026c45a4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026c45f8, &HorseRideEnemyBattle::init_);
BOTW_EXPORT(0x026c4af0, &HorseRideEnemyBattle::leave_);
BOTW_EXPORT(0x026c516c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026c5230, &HorseRideEnemyBattle::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026c4534, (&constructAiZero<HorseRideEnemyBattle, 0x02596418u, 0x10111518u, 0x8u>));

} // namespace uking::ai
