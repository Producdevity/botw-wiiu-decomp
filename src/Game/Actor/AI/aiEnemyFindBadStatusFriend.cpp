#include "Game/Actor/AI/aiEnemyFindBadStatusFriend.h"

namespace uking::ai {

bool EnemyFindBadStatusFriend::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bcb8u, 0x1048bcbcu, 0x100ea910u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ea900u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ea8f0u>>(type);
}

bool EnemyFindBadStatusFriend::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyFindBadStatusFriend::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool EnemyFindBadStatusFriend::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x025a92bc, (&constructAiZero<EnemyFindBadStatusFriend, kAiCtor, 0x100ea96cu>));
BOTW_EXPORT(0x025a9328, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025a9e14, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025a9e50, &aiPostLeave);
BOTW_EXPORT(0x025a9e5c, &EnemyFindBadStatusFriend::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025a9f18, &EnemyFindBadStatusFriend::isChangeable);

BOTW_EXPORT(0x025a9f54, &EnemyFindBadStatusFriend::isFinished);
BOTW_EXPORT(0x025a9fb8, &EnemyFindBadStatusFriend::isFailed);

} // namespace uking::ai
