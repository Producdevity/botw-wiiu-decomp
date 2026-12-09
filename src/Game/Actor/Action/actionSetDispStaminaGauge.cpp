// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetDispStaminaGauge.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SetDispStaminaGauge::loadParams_() {
    getDynamicParam(&mIsDisplay_d, "IsDisplay");
    getDynamicParam(&mIsDisplayEx_d, "IsDisplayEx");
}

bool SetDispStaminaGauge::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4a4u, 0x1048a4a8u, 0x1009a55cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009a54cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009a53cu>>(type);
}

BOTW_EXPORT(0x023a1bec, &constructAction<SetDispStaminaGauge, 0x1009a58cu>);
BOTW_EXPORT(0x023a1c5c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a1d14, &SetDispStaminaGauge::loadParams_);
BOTW_EXPORT(0x023a2230, &SetDispStaminaGauge::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
