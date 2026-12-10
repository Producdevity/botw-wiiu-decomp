// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventRegisterToDeathConter.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EventRegisterToDeathConter::loadParams_() {
    getDynamicParam(&mIsInitializeData_d, "IsInitializeData");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mGameDataName_d, "GameDataName");
}

bool EventRegisterToDeathConter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104884acu, 0x104884b0u, 0x10041638u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10041628u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10041618u>>(type);
}

bool EventRegisterToDeathConter::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x1046d6c0u);
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsInitializeData_d), 0x0);
    botw::abi::call<void>(0x032bc080u, gval_1, &mActorName_d, &mGameDataName_d, val_2);
    return true;
}

BOTW_EXPORT(0x021b7fd8, &EventRegisterToDeathConter::oneShot_);
BOTW_EXPORT(0x021b7f84, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b8020, &EventRegisterToDeathConter::loadParams_);
BOTW_EXPORT(0x021b880c, &EventRegisterToDeathConter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
