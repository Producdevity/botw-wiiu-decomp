#include "Game/Actor/AI/aiEnemyFortressWait.h"

namespace uking::ai {

bool EnemyFortressWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bce8u, 0x1048bcecu, 0x100eb36cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bce0u, 0x1048bce4u, 0x100eb34cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100eb33cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100eb32cu>>(type);
}

BOTW_EXPORT(0x025aee78, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025aef30, &EnemyFortressWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
