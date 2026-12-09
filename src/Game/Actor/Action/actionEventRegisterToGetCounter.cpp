// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventRegisterToGetCounter.h"

namespace uking::action {

void EventRegisterToGetCounter::loadParams_() {
    getDynamicParam(&mIsInitializeData_d, "IsInitializeData");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mGameDataName_d, "GameDataName");
}

bool EventRegisterToGetCounter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104884b4u, 0x104884b8u, 0x10041798u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10041788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10041778u>>(type);
}

BOTW_EXPORT(0x021b89ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b8a48, &EventRegisterToGetCounter::loadParams_);
BOTW_EXPORT(0x021b9234, &EventRegisterToGetCounter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
