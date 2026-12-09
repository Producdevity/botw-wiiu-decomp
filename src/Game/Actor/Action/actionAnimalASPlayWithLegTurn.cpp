// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalASPlayWithLegTurn.h"

namespace uking::action {

bool AnimalASPlayWithLegTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104873c0u, 0x104873bcu, 0x10016ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x10016fe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10016fd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10016fc0u>>(type);
}

BOTW_EXPORT(0x020c28d8, &AnimalASPlayWithLegTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
