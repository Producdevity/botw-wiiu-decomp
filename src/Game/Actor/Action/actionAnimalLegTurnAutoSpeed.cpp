// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalLegTurnAutoSpeed.h"

namespace uking::action {

bool AnimalLegTurnAutoSpeed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874a4u, 0x104874a0u, 0x10017858u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x10017848u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10017838u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10017828u>>(type);
}

BOTW_EXPORT(0x020c5938, &AnimalLegTurnAutoSpeed::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
