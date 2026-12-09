#include "Game/Actor/AI/aiEnemyFortressWatchKeepingWait.h"

namespace uking::ai {

bool EnemyFortressWatchKeepingWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bcf8u, 0x1048bcfcu, 0x100eb998u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bcf0u, 0x1048bcf4u, 0x100eb988u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100eb978u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100eb968u>>(type);
}

BOTW_EXPORT(0x025b3670, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025b36ac, &aiPostLeave);
BOTW_EXPORT(0x025b36b8, &EnemyFortressWatchKeepingWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
