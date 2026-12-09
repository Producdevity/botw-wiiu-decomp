// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionItemConductorDemoBind.h"

namespace uking::action {

void ItemConductorDemoBind::leave_() {}

void ItemConductorDemoBind::loadParams_() {
    getDynamicParam(&mRotOffsetX_d, "RotOffsetX");
    getDynamicParam(&mRotOffsetY_d, "RotOffsetY");
    getDynamicParam(&mRotOffsetZ_d, "RotOffsetZ");
    getDynamicParam(&mTransOffsetX_d, "TransOffsetX");
    getDynamicParam(&mTransOffsetY_d, "TransOffsetY");
    getDynamicParam(&mTransOffsetZ_d, "TransOffsetZ");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mNodeName_d, "NodeName");
}

bool ItemConductorDemoBind::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104897ccu, 0x104897d0u, 0x10073868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10073858u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10073848u>>(type);
}

BOTW_EXPORT(0x022b8580, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022b8ffc, &ItemConductorDemoBind::leave_);
BOTW_EXPORT(0x022b9000, &ItemConductorDemoBind::loadParams_);
BOTW_EXPORT(0x022ba830, &ItemConductorDemoBind::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
