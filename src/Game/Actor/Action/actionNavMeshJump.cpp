// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNavMeshJump.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NavMeshJump::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489be0u, 0x10489be4u, 0x1007fbb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048775cu, 0x10487758u, 0x1007fba4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007fb94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007fb84u>>(type);
}

BOTW_EXPORT(0x023062bc, &NavMeshJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023063b8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022c059cu>);

BOTW_EXPORT(0x02306130, &constructActionWithPad<NavMeshJump, 0x1007fbe4u, 0x022c0478u, 0x60u>);

} // namespace uking::action
