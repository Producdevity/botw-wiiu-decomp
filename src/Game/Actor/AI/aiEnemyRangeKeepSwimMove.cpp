#include "Game/Actor/AI/aiEnemyRangeKeepSwimMove.h"

namespace uking::ai {

bool EnemyRangeKeepSwimMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bdf0u, 0x1048bdecu, 0x100f0114u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f0104u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f00f4u>>(type);
}

BOTW_EXPORT(0x025ddf34, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025ddf70, &aiPostLeave);
BOTW_EXPORT(0x025ddf7c, &EnemyRangeKeepSwimMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025de038, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
