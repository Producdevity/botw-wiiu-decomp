// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetItemDataToPouch.h"

namespace uking::action {

void EventSetItemDataToPouch::loadParams_() {
    getDynamicParam(&mSharpWeaponAddValue_d, "SharpWeaponAddValue");
    getDynamicParam(&mSharpWeaponAddType_d, "SharpWeaponAddType");
    getDynamicParam(&mTargetActorName_d, "TargetActorName");
}

bool EventSetItemDataToPouch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488548u, 0x1048854cu, 0x10042fc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10042fb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10042fa0u>>(type);
}

BOTW_EXPORT(0x021c02b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021c039c, &EventSetItemDataToPouch::loadParams_);
BOTW_EXPORT(0x021c0d8c, &EventSetItemDataToPouch::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
