// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmFlyMove.h"

namespace uking::action {

bool SwarmFlyMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa48u, 0x1048aa4cu, 0x100abf70u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879acu, 0x104879a8u, 0x100abf60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100abf50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100abf40u>>(type);
}

BOTW_EXPORT(0x0240a50c, &SwarmFlyMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
