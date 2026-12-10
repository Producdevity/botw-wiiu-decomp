// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventRegisterToGetCounter.h"

#include "Game/Actor/Action/actionCommon.h"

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

bool EventRegisterToGetCounter::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x1046d6c0u);
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsInitializeData_d), 0x0);
    botw::abi::call<void>(0x032bc468u, gval_1, &mActorName_d, &mGameDataName_d, val_2);
    return true;
}

BOTW_EXPORT(0x021b8a00, &EventRegisterToGetCounter::oneShot_);
BOTW_EXPORT(0x021b89ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b8a48, &EventRegisterToGetCounter::loadParams_);
BOTW_EXPORT(0x021b9234, &EventRegisterToGetCounter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
