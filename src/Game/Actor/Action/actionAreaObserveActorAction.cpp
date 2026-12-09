// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaObserveActorAction.h"

namespace uking::action {

bool AreaObserveActorAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b18u, 0x10487b1cu, 0x1029ebbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487614u, 0x10487618u, 0x1029ebacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1029eb9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029eb8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029eb7cu>>(type);
}

BOTW_EXPORT(0x0327fb44, &AreaObserveActorAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
