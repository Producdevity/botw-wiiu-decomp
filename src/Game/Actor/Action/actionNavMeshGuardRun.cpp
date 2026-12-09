// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNavMeshGuardRun.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NavMeshGuardRun::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489bd0u, 0x10489bd4u, 0x1007f89cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489128u, 0x1048912cu, 0x1007f88cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007f87cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007f86cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007f85cu>>(type);
}

BOTW_EXPORT(0x02305ce8, &NavMeshGuardRun::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02305b60, &constructActionWithPad<NavMeshGuardRun, 0x1007f8bcu, 0x023066e4u, 0x64u>);

} // namespace uking::action
