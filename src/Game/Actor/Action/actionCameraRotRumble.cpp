// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCameraRotRumble.h"

namespace uking::action {

bool CameraRotRumble::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcbcu, 0x10492904u, 0x10299c80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10299c70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10299c60u>>(type);
}

void CameraRotRumble::loadParams_() {
    getDynamicParam(&mPattern_d, "Pattern");
    getDynamicParam(&mCount_d, "Count");
    getDynamicParam(&mPower_d, "Power");
}

BOTW_EXPORT(0x03261fe4, &CameraRotRumble::loadParams_);
BOTW_EXPORT(0x032627b8, &CameraRotRumble::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03262874, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
