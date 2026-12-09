// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStepDoubleLargeAttack.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool StepDoubleLargeAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a978u, 0x1048a97cu, 0x100a9870u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487f38u, 0x10487f3cu, 0x100a9860u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a9828u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a9818u>>(type);
}

BOTW_EXPORT(0x023fafd0, &StepDoubleLargeAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023faec8,
            &constructActionWithPad<StepDoubleLargeAttack, 0x100a9880u, 0x023f9d34u, 0x7cu>);

} // namespace uking::action
