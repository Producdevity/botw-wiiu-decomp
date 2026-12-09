// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetFixed.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventSetFixed::loadParams_() {
    getAITreeVariable(&mIsChangeToFixedInDemo_a, "IsChangeToFixedInDemo");
}

bool EventSetFixed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488528u, 0x1048852cu, 0x10042a6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10042a5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10042a4cu>>(type);
}

BOTW_EXPORT(0x021be1dc, &constructAction<EventSetFixed, 0x10042a9cu>);
BOTW_EXPORT(0x021be248, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021be378, &EventSetFixed::loadParams_);
BOTW_EXPORT(0x021be49c, &EventSetFixed::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
