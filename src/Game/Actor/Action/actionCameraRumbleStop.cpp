// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCameraRumbleStop.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void CameraRumbleStop::loadParams_() { getAITreeVariable(&mCamVibId_a, "CamVibId"); }

bool CameraRumbleStop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcc8u, 0x10492910u, 0x1029a088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029a078u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029a068u>>(type);
}

BOTW_EXPORT(0x0326434c, &constructAction<CameraRumbleStop, 0x1029a0a4u>);
BOTW_EXPORT(0x03264404, &CameraRumbleStop::loadParams_);
BOTW_EXPORT(0x032644f0, &CameraRumbleStop::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032645ac, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
