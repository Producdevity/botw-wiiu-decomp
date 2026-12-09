// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSquatMove.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSquatMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490034u, 0x104910d0u, 0x101d8e00u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8df0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8de0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8dd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8dc0u>>(type);
}

BOTW_EXPORT(0x02cd9214, &PlayerSquatMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd9354, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd7ca4, &constructActionWithPad<PlayerSquatMove, 0x101d8eb8u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
