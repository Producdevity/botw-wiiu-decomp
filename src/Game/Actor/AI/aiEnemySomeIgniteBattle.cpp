// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemySomeIgniteBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EnemySomeIgniteBattle::loadParams_() {
    botw::abi::call<void>(0x0252e858u, this); // uking::ai::BreathAttackEnemyBattle::loadParams_
    getStaticParam(&mIgniteNum_s, "IgniteNum");
}

bool EnemySomeIgniteBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be5cu, 0x1048be60u, 0x100f29ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b6fcu, 0x1048b700u, 0x100f29bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f29acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f299cu>>(type);
}

BOTW_EXPORT(0x025f5b7c, &EnemySomeIgniteBattle::loadParams_);

BOTW_EXPORT(0x025f6454, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025f64a8, &EnemySomeIgniteBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
