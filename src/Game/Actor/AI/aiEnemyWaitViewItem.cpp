#include "Game/Actor/AI/aiEnemyWaitViewItem.h"

namespace uking::ai {

bool EnemyWaitViewItem::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bce0u, 0x1048bce4u, 0x100f42e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f42d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f42c0u>>(type);
}

bool EnemyWaitViewItem::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyWaitViewItem::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x025fe40c, (&constructAiZero<EnemyWaitViewItem, kAiCtor, 0x100f43b0u>));
BOTW_EXPORT(0x025fe478, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025ff930, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025ff96c, &aiPostLeave);
BOTW_EXPORT(0x025ff978, &EnemyWaitViewItem::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025ffaa4, &EnemyWaitViewItem::isChangeable);

BOTW_EXPORT(0x025ffa40, &EnemyWaitViewItem::isFailed);

} // namespace uking::ai
