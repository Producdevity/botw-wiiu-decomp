// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCameraRumbleStopWithDamping.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool CameraRumbleStopWithDamping::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcccu, 0x10492914u, 0x1029a1c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029a1b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029a1a4u>>(type);
}

void CameraRumbleStopWithDamping::loadParams_() {
    getDynamicParam(&mDampingTime_d, "DampingTime");
    getAITreeVariable(&mCamVibId_a, "CamVibId");
}

BOTW_EXPORT(0x03264ab8, &CameraRumbleStopWithDamping::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03264b74, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032646c8, &CameraRumbleStopWithDamping::loadParams_);

BOTW_EXPORT(0x03264600, &constructAction<CameraRumbleStopWithDamping, 0x1029a1ecu>);

} // namespace uking::action
