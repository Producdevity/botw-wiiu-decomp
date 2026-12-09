// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventRecoverPlayerCondition.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventRecoverPlayerCondition::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488494u, 0x10488498u, 0x10041290u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10041280u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10041270u>>(type);
}

BOTW_EXPORT(0x021b76d8, &constructAction<EventRecoverPlayerCondition, 0x100412a8u>);
BOTW_EXPORT(0x021b773c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b78b4, &EventRecoverPlayerCondition::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
