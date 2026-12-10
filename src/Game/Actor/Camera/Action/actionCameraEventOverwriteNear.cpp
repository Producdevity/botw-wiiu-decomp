// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventOverwriteNear.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool CameraEventOverwriteNear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc48u, 0x104905acu, 0x101b7970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b7960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b7950u>>(type);
}

void CameraEventOverwriteNear::loadParams_() { getDynamicParam(&mNear_d, "Near"); }

void CameraEventOverwriteNear::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::fieldPtr(this, 0x10));
    if (res_1 == 0) {
        return;
    }
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mNear_d), 0x0);
    botw::abi::call<void>(0x02c0f270u, (res_1 + 0x550u), fval_2);
}

void CameraEventOverwriteNear::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::fieldPtr(this, 0x10));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x02c0f2e0u, (res_1 + 0x550u));
}

BOTW_EXPORT(0x02bc090c, &CameraEventOverwriteNear::enter_);
BOTW_EXPORT(0x02bc0954, &CameraEventOverwriteNear::leave_);
BOTW_EXPORT(0x02bc0988, &CameraEventOverwriteNear::loadParams_);
BOTW_EXPORT(0x02bc0e10, &CameraEventOverwriteNear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
