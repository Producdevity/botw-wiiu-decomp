// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStepDoubleAttack.h"

namespace uking::action {

bool StepDoubleAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f38u, 0x10487f3cu, 0x100a9644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a960cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a95fcu>>(type);
}

BOTW_EXPORT(0x023fad74, &StepDoubleAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
