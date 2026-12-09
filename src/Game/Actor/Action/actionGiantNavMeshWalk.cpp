// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantNavMeshWalk.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GiantNavMeshWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489138u, 0x1048913cu, 0x10064c78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489130u, 0x10489134u, 0x10064c68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489128u, 0x1048912cu, 0x10064c58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10064c48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10064c38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10064c28u>>(type);
}

BOTW_EXPORT(0x0225e4b4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0225e1acu>);
BOTW_EXPORT(0x0225e5dc, &GiantNavMeshWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0225e450, &constructActionWithPad<GiantNavMeshWalk, 0x10064c94u, 0x0225e140u, 0x68u>);

} // namespace uking::action
