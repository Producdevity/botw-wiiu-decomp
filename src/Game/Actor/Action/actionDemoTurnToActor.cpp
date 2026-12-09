// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoTurnToActor.h"

namespace uking::action {

bool DemoTurnToActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e88u, 0x10487e84u, 0x10030c9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e80u, 0x10487e7cu, 0x10030c7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e78u, 0x10487e74u, 0x10030c6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10030c5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10030c4cu>>(type);
}

BOTW_EXPORT(0x0215b748, &DemoTurnToActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
