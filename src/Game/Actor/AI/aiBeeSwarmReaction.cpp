#include "Game/Actor/AI/aiBeeSwarmReaction.h"

namespace uking::ai {

bool BeeSwarmReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b600u, 0x1048b604u, 0x100d3f90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d3f80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d3f70u>>(type);
}

BOTW_EXPORT(0x0250f1e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0250fefc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0250ff38, &aiPostLeave);
BOTW_EXPORT(0x0250ff44, &BeeSwarmReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
