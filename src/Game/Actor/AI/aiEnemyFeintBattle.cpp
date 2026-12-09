// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyFeintBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EnemyFeintBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mIsAttackEnd_s, "IsAttackEnd");
}

bool EnemyFeintBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bcb0u, 0x1048bcb4u, 0x100ea6c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100ea6a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ea694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ea684u>>(type);
}

BOTW_EXPORT(0x025a8b90, &EnemyFeintBattle::loadParams_);

BOTW_EXPORT(0x025a872c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025a90fc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025a91c0, &EnemyFeintBattle::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x025a86c0, (&constructAiZero<EnemyFeintBattle, 0x02596418u, 0x100ea790u, 0x4u>));

} // namespace uking::ai
