// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventCancelSleepTargetActor.h"

namespace uking::action {

void EventCancelSleepTargetActor::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mInstanceName_d, "InstanceName");
}

bool EventCancelSleepTargetActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104882fcu, 0x10488300u, 0x1003c864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003c854u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003c844u>>(type);
}

BOTW_EXPORT(0x0219cae8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0219cc7c, &EventCancelSleepTargetActor::loadParams_);
BOTW_EXPORT(0x0219d88c, &EventCancelSleepTargetActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
