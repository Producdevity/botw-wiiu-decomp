// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRegistedActorDeadCheck.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool RegistedActorDeadCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a208u, 0x1048a20cu, 0x10092174u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a1f8u, 0x1048a1fcu, 0x10092164u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a1f0u, 0x1048a1f4u, 0x10092154u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10092134u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10092124u>>(type);
}

BOTW_EXPORT(0x023715c8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02370d38u>);
BOTW_EXPORT(0x0237182c, &RegistedActorDeadCheck::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02371564,
            &constructActionWithPad<RegistedActorDeadCheck, 0x1009218cu, 0x02370cccu, 0x298u>);

} // namespace uking::action
