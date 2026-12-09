// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventRegisterToDeathConter.h"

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

BOTW_EXPORT(0x021b7f84, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b8020, &EventRegisterToDeathConter::loadParams_);
BOTW_EXPORT(0x021b880c, &EventRegisterToDeathConter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
