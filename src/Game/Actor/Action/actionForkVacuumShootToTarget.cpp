// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkVacuumShootToTarget.h"

namespace uking::action {

bool ForkVacuumShootToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488bf8u, 0x10488bfcu, 0x1005b47cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005b46cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005b45cu>>(type);
}

BOTW_EXPORT(0x02227e28, &ForkVacuumShootToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
