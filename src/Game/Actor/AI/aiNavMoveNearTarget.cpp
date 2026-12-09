#include "Game/Actor/AI/aiNavMoveNearTarget.h"

namespace uking::ai {

bool NavMoveNearTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cd98u, 0x1048cd9cu, 0x1012b7acu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b82cu, 0x1048b828u, 0x1012b79cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012b78cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012b77cu>>(type);
}

BOTW_EXPORT(0x0277ff98, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027808c0u>);
BOTW_EXPORT(0x02780514, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02780550, &aiPostLeave);
BOTW_EXPORT(0x0278055c, &NavMoveNearTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
