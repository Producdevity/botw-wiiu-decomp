// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNavMeshGrabLeftWalk.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NavMeshGrabLeftWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489bc0u, 0x10489bc4u, 0x1007f574u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489128u, 0x1048912cu, 0x1007f564u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007f554u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007f544u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007f534u>>(type);
}

BOTW_EXPORT(0x023056fc, &NavMeshGrabLeftWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023055d0,
            &constructActionWithPad<NavMeshGrabLeftWalk, 0x1007f598u, 0x023066e4u, 0x64u>);

} // namespace uking::action
