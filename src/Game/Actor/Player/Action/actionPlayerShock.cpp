// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerShock.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerShock::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490000u, 0x104910a0u, 0x101d7974u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d7964u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d7954u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d7944u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d7934u>>(type);
}

BOTW_EXPORT(0x02cd00f8, &PlayerShock::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd0238, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ccfd04, &constructActionWithPad<PlayerShock, 0x101d79a8u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
