#include "Game/Actor/AI/aiAroundEnemyCheckSelect.h"

namespace uking::ai {

bool AroundEnemyCheckSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b3a0u, 0x1048b3a4u, 0x100cc6fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cc6ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cc6dcu>>(type);
}

bool AroundEnemyCheckSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool AroundEnemyCheckSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x024e4d84, (&constructAiZero<AroundEnemyCheckSelect, kAiCtor, 0x100cc734u>));
BOTW_EXPORT(0x024e4df0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024e50e8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024e5124, &aiPostLeave);
BOTW_EXPORT(0x024e5130, &AroundEnemyCheckSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024e51ec, &AroundEnemyCheckSelect::isFinished);
BOTW_EXPORT(0x024e5228, &AroundEnemyCheckSelect::isFailed);

} // namespace uking::ai
