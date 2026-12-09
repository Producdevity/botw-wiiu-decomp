// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaActorObserveByGroup.h"

namespace uking::action {

bool AreaActorObserveByGroup::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487624u, 0x10487628u, 0x1001b894u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487614u, 0x10487618u, 0x1001b884u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1001b874u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001b864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001b854u>>(type);
}

BOTW_EXPORT(0x020dd398, &AreaActorObserveByGroup::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
