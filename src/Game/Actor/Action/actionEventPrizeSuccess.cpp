// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPrizeSuccess.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventPrizeSuccess::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048848cu, 0x10488490u, 0x10041154u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10041144u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10041134u>>(type);
}

bool EventPrizeSuccess::oneShot_() { return true; }

void EventPrizeSuccess::loadParams_() { getDynamicParam(&mPrizeNumber_d, "PrizeNumber"); }

BOTW_EXPORT(0x021b7614, &EventPrizeSuccess::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021b71d8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b76d0, &EventPrizeSuccess::oneShot_);
BOTW_EXPORT(0x021b722c, &EventPrizeSuccess::loadParams_);

BOTW_EXPORT(0x021b716c, &constructAction<EventPrizeSuccess, 0x10041170u>);

} // namespace uking::action
