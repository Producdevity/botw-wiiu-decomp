// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNavMeshGuardWalk.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NavMeshGuardWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489bd8u, 0x10489bdcu, 0x1007fa2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489128u, 0x1048912cu, 0x1007fa1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007fa0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007f9fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007f9ecu>>(type);
}

BOTW_EXPORT(0x02305ff0, &NavMeshGuardWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02305e28, &constructActionWithPad<NavMeshGuardWalk, 0x1007fa54u, 0x023066e4u, 0x64u>);

} // namespace uking::action
