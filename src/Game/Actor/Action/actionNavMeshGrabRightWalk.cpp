// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNavMeshGrabRightWalk.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NavMeshGrabRightWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489bc8u, 0x10489bccu, 0x1007f708u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489128u, 0x1048912cu, 0x1007f6f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007f6e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007f6d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007f6c8u>>(type);
}

BOTW_EXPORT(0x023059c4, &NavMeshGrabRightWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02305898,
            &constructActionWithPad<NavMeshGrabRightWalk, 0x1007f72cu, 0x023066e4u, 0x64u>);

} // namespace uking::action
