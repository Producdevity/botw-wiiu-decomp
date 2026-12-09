// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventHoverNullASPlay.h"

namespace uking::action {

bool EventHoverNullASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883b4u, 0x104883b8u, 0x1003e824u>,
        sead::RuntimeTypeInfo::TypeNode<0x104883acu, 0x104883b0u, 0x1003e814u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003e804u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003e7f4u>>(type);
}

BOTW_EXPORT(0x021a7558, &EventHoverNullASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
