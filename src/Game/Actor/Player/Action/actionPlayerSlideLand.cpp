// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSlideLand.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSlideLand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490024u, 0x104910c4u, 0x101d8900u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d88f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d88e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d88d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d88c0u>>(type);
}

BOTW_EXPORT(0x02cd6258, &PlayerSlideLand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd6398, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd5d58, &constructActionWithPad<PlayerSlideLand, 0x101d8944u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
