// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaActorObserve.h"

namespace uking::action {

bool AreaActorObserve::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048761cu, 0x10487620u, 0x1001b674u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487614u, 0x10487618u, 0x1001b664u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1001b654u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001b644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001b634u>>(type);
}

BOTW_EXPORT(0x020dcb30, &AreaActorObserve::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
