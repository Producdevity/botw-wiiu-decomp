#include "Game/Actor/AI/aiEnemyEscapeMove.h"

namespace uking::ai {

bool EnemyEscapeMove::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyEscapeMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bca4u, 0x1048bca0u, 0x100ea214u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ea204u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ea1f4u>>(type);
}

BOTW_EXPORT(0x025a4fb0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025a5004, &EnemyEscapeMove::isChangeable);
BOTW_EXPORT(0x025a744c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025a7488, &aiPostLeave);
BOTW_EXPORT(0x025a7494, &EnemyEscapeMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
