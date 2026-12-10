// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCameraRumble.h"

namespace uking::action {

bool CameraRumble::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcc0u, 0x10492908u, 0x10299dccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10299dbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10299dacu>>(type);
}

void CameraRumble::loadParams_() {
    getDynamicParam(&mPattern_d, "Pattern");
    getDynamicParam(&mCount_d, "Count");
    getDynamicParam(&mPower_d, "Power");
    getDynamicParam(&mSideways_d, "Sideways");
}

BOTW_EXPORT(0x03262a1c, &CameraRumble::loadParams_);
BOTW_EXPORT(0x032634e0, &CameraRumble::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0326359c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
