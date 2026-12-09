// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDestinationMove.h"

namespace uking::action {

bool PlayerDestinationMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fec8u, 0x10490f6cu, 0x101ccbd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fe44u, 0x10490eb8u, 0x101ccbc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ccbb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ccba4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ccb94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ccb84u>>(type);
}

BOTW_EXPORT(0x02c7f1d0, &PlayerDestinationMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c7f350, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
