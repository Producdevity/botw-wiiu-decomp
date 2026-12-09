// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNavMeshEscape.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NavMeshEscape::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489bb0u, 0x10489bb4u, 0x1007f254u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489128u, 0x1048912cu, 0x1007f244u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007f234u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007f224u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007f214u>>(type);
}

BOTW_EXPORT(0x02304fc4, &NavMeshEscape::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02304e98, &constructActionWithPad<NavMeshEscape, 0x1007f270u, 0x023066e4u, 0x64u>);

} // namespace uking::action
