// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerAtnMove.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerAtnMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe4cu, 0x10490ec0u, 0x101c84ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c84dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c84ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c84bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c84acu>>(type);
}

BOTW_EXPORT(0x02c61410, &PlayerAtnMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c61550, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c60948, &constructActionWithPad<PlayerAtnMove, 0x101c854cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
