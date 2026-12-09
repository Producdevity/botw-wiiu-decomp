// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNavMeshRun.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NavMeshRun::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c18u, 0x10489c1cu, 0x100803d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489128u, 0x1048912cu, 0x100803c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100803b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100803a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10080394u>>(type);
}

BOTW_EXPORT(0x02308364, &NavMeshRun::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02308238, &constructActionWithPad<NavMeshRun, 0x100803ecu, 0x023066e4u, 0x64u>);

} // namespace uking::action
