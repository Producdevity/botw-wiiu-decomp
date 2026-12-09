#include "Game/Actor/AI/aiEnemyEscapeRoot.h"

namespace uking::ai {

bool EnemyEscapeRoot::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyEscapeRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bcacu, 0x1048bca8u, 0x100ea48cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ea47cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ea46cu>>(type);
}

BOTW_EXPORT(0x025a7668, (&constructAiZero<EnemyEscapeRoot, kAiCtor, 0x100ea574u>));
BOTW_EXPORT(0x025a76d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025a7728, &EnemyEscapeRoot::isChangeable);
BOTW_EXPORT(0x025a85bc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025a85f8, &aiPostLeave);
BOTW_EXPORT(0x025a8604, &EnemyEscapeRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
