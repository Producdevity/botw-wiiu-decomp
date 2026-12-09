// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBackAttackEnemyBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void BackAttackEnemyBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mBackAttackAngle_s, "BackAttackAngle");
}

bool BackAttackEnemyBattle::init_(sead::Heap* heap) { return true; }

void BackAttackEnemyBattle::leave_() { botw::abi::call<void>(0x02596e60u, this); }

bool BackAttackEnemyBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b56cu, 0x1048b568u, 0x100d28acu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100d2864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d2854u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d2844u>>(type);
}

BOTW_EXPORT(0x02508c4c, &BackAttackEnemyBattle::loadParams_);

BOTW_EXPORT(0x02508228, &BackAttackEnemyBattle::init_);
BOTW_EXPORT(0x02508c48, &BackAttackEnemyBattle::leave_);
BOTW_EXPORT(0x025091d4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02509298, &BackAttackEnemyBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
