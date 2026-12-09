// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSleepTargetActor.h"

namespace uking::action {

void EventSleepTargetActor::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mInstanceName_d, "InstanceName");
}

bool EventSleepTargetActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488590u, 0x10488594u, 0x10043968u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10043958u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10043948u>>(type);
}

BOTW_EXPORT(0x021c3998, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021c3b2c, &EventSleepTargetActor::loadParams_);
BOTW_EXPORT(0x021c473c, &EventSleepTargetActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
