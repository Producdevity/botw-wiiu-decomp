// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFixedOrConstraint.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FixedOrConstraint::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048863cu, 0x10488640u, 0x10046a0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100469fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100469ecu>>(type);
}

BOTW_EXPORT(0x021d37d8, &constructAction<FixedOrConstraint, 0x10046a24u>);
BOTW_EXPORT(0x021d383c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021d39a8, &FixedOrConstraint::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
