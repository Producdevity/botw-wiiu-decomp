// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCameraRumbleStopWithDamping.h"

#include "Game/Actor/Action/actionCommon.h"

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

bool CameraRumbleStopWithDamping::oneShot_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mCamVibId_a), 0x0);
    if (static_cast<s32>(val_1) == -1) {
        return true;
    }
    detail::writeField<u32>(detail::ptrOf(mCamVibId_a), 0x0, static_cast<u32>(0xffffffffu));
    auto* gval_2 = detail::readGlobalPtr(0x1047b444u);
    if (gval_2 == nullptr) {
        return true;
    }
    botw::abi::call<void>(0x0361fde8u, gval_2, val_1,
                          detail::readField<f32>(detail::ptrOf(mDampingTime_d), 0x0));
    return true;
}

BOTW_EXPORT(0x03264670, &CameraRumbleStopWithDamping::oneShot_);
BOTW_EXPORT(0x03264ab8, &CameraRumbleStopWithDamping::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03264b74, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032646c8, &CameraRumbleStopWithDamping::loadParams_);

BOTW_EXPORT(0x03264600, &constructAction<CameraRumbleStopWithDamping, 0x1029a1ecu>);

} // namespace uking::action
