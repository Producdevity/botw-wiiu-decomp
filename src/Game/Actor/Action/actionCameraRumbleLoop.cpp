// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCameraRumbleLoop.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool CameraRumbleLoop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcc4u, 0x1049290cu, 0x10299f24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10299f14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10299f04u>>(type);
}

void CameraRumbleLoop::loadParams_() {
    getDynamicParam(&mPattern_d, "Pattern");
    getDynamicParam(&mPower_d, "Power");
    getDynamicParam(&mSideways_d, "Sideways");
    getAITreeVariable(&mCamVibId_a, "CamVibId");
}

BOTW_EXPORT(0x03263764, &CameraRumbleLoop::loadParams_);
BOTW_EXPORT(0x032635f0, &constructAction<CameraRumbleLoop, 0x10299f68u>);
BOTW_EXPORT(0x03264234, &CameraRumbleLoop::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032642f0, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
