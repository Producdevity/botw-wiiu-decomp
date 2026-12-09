// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDisplayWait.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerDisplayWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fedcu, 0x10490f80u, 0x101cd6dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cd6ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cd68cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cd67cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cd66cu>>(type);
}

BOTW_EXPORT(0x02c85b14, &PlayerDisplayWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c85c54, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c85388, &constructActionWithPad<PlayerDisplayWait, 0x101cd70cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
