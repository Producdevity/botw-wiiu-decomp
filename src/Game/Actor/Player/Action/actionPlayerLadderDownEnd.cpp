// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderDownEnd.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerLadderDownEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff78u, 0x10491018u, 0x101d21d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d21c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d21b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d21a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2198u>>(type);
}

BOTW_EXPORT(0x02ca3790, &PlayerLadderDownEnd::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca38d0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca31d8,
            &constructActionWithPad<PlayerLadderDownEnd, 0x101d2214u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
