// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyBattleWithAreaCheck.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EnemyBattleWithAreaCheck::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackVMin_s, "AttackVMin");
    getStaticParam(&mAttackVMax_s, "AttackVMax");
    getStaticParam(&mAttackFar_s, "AttackFar");
}

bool EnemyBattleWithAreaCheck::init_(sead::Heap* heap) { return true; }

void EnemyBattleWithAreaCheck::leave_() { botw::abi::call<void>(0x02596e60u, this); }

bool EnemyBattleWithAreaCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc28u, 0x1048bc2cu, 0x100e85d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100e85c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e85b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e85a4u>>(type);
}

BOTW_EXPORT(0x02598298, &EnemyBattleWithAreaCheck::loadParams_);

BOTW_EXPORT(0x02598230, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02598284, &EnemyBattleWithAreaCheck::init_);
BOTW_EXPORT(0x02598294, &EnemyBattleWithAreaCheck::leave_);
BOTW_EXPORT(0x02598534, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025985f8, &EnemyBattleWithAreaCheck::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
