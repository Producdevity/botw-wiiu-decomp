// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCameraRumbleStop.h"

#include "Game/Actor/Action/actionCommon.h"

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

bool CameraRumbleStop::oneShot_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mCamVibId_a), 0x0);
    if (static_cast<s32>(val_1) == -1) {
        return true;
    }
    detail::writeField<u32>(detail::ptrOf(mCamVibId_a), 0x0, static_cast<u32>(0xffffffffu));
    auto* gval_2 = detail::readGlobalPtr(0x1047b444u);
    if (gval_2 == nullptr) {
        return true;
    }
    botw::abi::call<void>(0x0361f468u, gval_2, val_1);
    return true;
}

BOTW_EXPORT(0x032643b8, &CameraRumbleStop::oneShot_);
BOTW_EXPORT(0x0326434c, &constructAction<CameraRumbleStop, 0x1029a0a4u>);
BOTW_EXPORT(0x03264404, &CameraRumbleStop::loadParams_);
BOTW_EXPORT(0x032644f0, &CameraRumbleStop::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032645ac, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
