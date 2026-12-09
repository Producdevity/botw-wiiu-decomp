// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniGuardSideWalk.h"

namespace uking::action {

bool GuardianMiniGuardSideWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104892f0u, 0x104892f4u, 0x10068e38u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892e8u, 0x104892ecu, 0x10068e28u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892e0u, 0x104892e4u, 0x10068e18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10068e08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10068df8u>>(type);
}

BOTW_EXPORT(0x022719a8, &GuardianMiniGuardSideWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
