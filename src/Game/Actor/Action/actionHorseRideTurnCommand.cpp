// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideTurnCommand.h"

namespace uking::action {

bool HorseRideTurnCommand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048958cu, 0x10489588u, 0x1006f4b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f8u, 0x104894fcu, 0x1006f45cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f0u, 0x104894f4u, 0x1006f44cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e8u, 0x104894ecu, 0x1006f43cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006f42cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006f41cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006f40cu>>(type);
}

BOTW_EXPORT(0x0229c8e0, &HorseRideTurnCommand::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
