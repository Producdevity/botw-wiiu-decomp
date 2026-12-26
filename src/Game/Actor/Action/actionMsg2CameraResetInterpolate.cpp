// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMsg2CameraResetInterpolate.h"
#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Msg2CameraResetInterpolate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b68u, 0x10489b6cu, 0x1007e708u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007e6f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007e6e8u>>(type);
}

void Msg2CameraResetInterpolate::loadParams_() {
    getDynamicParam(&mInterpolateParam_d, "InterpolateParam");
}

bool Msg2CameraResetInterpolate::oneShot_() {
    constexpr u32 kBaseProcMgr = 0x1047c244u;
    botw::GuestLocal<gptr<void>> camera(nullptr);
    botw::abi::call<void>(0x02e65d34u, camera.ptr());
    if (detail::ptrOf(*camera) == nullptr)
        return true;
    auto* proc_mgr = detail::readGlobalPtr(kBaseProcMgr);
    if (proc_mgr == nullptr ||
        botw::abi::call<u32>(0x0378f2d4u, proc_mgr, detail::ptrOf(*camera), 0) == 0u) {
        return true;
    }
    botw::GuestLocal<gptr<be<f32>>> interpolate_param(nullptr);
    botw::abi::call<void>(0x02c09a0cu, detail::ptrOf(*camera), interpolate_param.ptr());
    if (auto* param = detail::ptrOf(*interpolate_param)) {
        *param = static_cast<f32>(*mInterpolateParam_d);
        botw::GuestLocal<be<u32>> message(0x8800008u);
        auto* link = detail::readPtr(detail::ptrOf(*camera), 0x3d8);
        botw::abi::call<void>(0x030e9a28u, this, link, message.ptr(), param);
    }
    return true;
}

BOTW_EXPORT(0x02301c90, &Msg2CameraResetInterpolate::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02301d4c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02301868, &Msg2CameraResetInterpolate::loadParams_);

BOTW_EXPORT(0x02301740, &constructAction<Msg2CameraResetInterpolate, 0x1007e734u>);
BOTW_EXPORT(0x023017ac, &Msg2CameraResetInterpolate::oneShot_);

} // namespace uking::action
