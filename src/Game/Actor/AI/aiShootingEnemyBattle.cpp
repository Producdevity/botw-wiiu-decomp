// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiShootingEnemyBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ShootingEnemyBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mOutScreenAttackNum_s, "OutScreenAttackNum");
    getStaticParam(&mOutScreenDist_s, "OutScreenDist");
    getStaticParam(&mOutScrnAtkOffset_s, "OutScrnAtkOffset");
    getStaticParam(&mOutScrnAtkOffsetY_s, "OutScrnAtkOffsetY");
}

bool ShootingEnemyBattle::init_(sead::Heap* heap) { return true; }

void ShootingEnemyBattle::leave_() { botw::abi::call<void>(0x02596e60u, this); }

bool ShootingEnemyBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c65cu, 0x1048c660u, 0x10152468u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x10152448u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10152438u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10152428u>>(type);
}

BOTW_EXPORT(0x0289d7ec, &ShootingEnemyBattle::loadParams_);

BOTW_EXPORT(0x0289d3e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0289d434, &ShootingEnemyBattle::init_);
BOTW_EXPORT(0x0289d7e8, &ShootingEnemyBattle::leave_);
BOTW_EXPORT(0x0289e27c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0289e340, &ShootingEnemyBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
