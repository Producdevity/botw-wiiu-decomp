#include "Game/Actor/AI/aiSwarmReaction.h"

namespace uking::ai {

bool SwarmReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd4cu, 0x1048dd50u, 0x10161c24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10161c14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10161c04u>>(type);
}

BOTW_EXPORT(0x0290d688, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0290dfcc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0290e008, &aiPostLeave);
BOTW_EXPORT(0x0290e014, &SwarmReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
