// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventCheckAndCreateEquip.h"

namespace uking::action {

void EventCheckAndCreateEquip::loadParams_() {
    getDynamicParam(&mSharpWeaponAddValue_d, "SharpWeaponAddValue");
    getDynamicParam(&mSharpWeaponAddType_d, "SharpWeaponAddType");
    getDynamicParam(&mTargetActorName_d, "TargetActorName");
}

bool EventCheckAndCreateEquip::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048830cu, 0x10488310u, 0x1003cd2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003cd1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003cd0cu>>(type);
}

BOTW_EXPORT(0x0219e23c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0219e9f8, &EventCheckAndCreateEquip::loadParams_);
BOTW_EXPORT(0x0219f5b4, &EventCheckAndCreateEquip::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
