// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventOverwriteFar.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool CameraEventOverwriteFar::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc44u, 0x104905a8u, 0x101b7824u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b7814u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b7804u>>(type);
}

void CameraEventOverwriteFar::loadParams_() { getDynamicParam(&mFar_d, "Far"); }

void CameraEventOverwriteFar::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::fieldPtr(this, 0x10));
    if (res_1 == 0) {
        return;
    }
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mFar_d), 0x0);
    botw::abi::call<void>(0x02c0f3e0u, (res_1 + 0x550u), fval_2);
}

void CameraEventOverwriteFar::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::fieldPtr(this, 0x10));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x02c0f444u, (res_1 + 0x550u));
}

BOTW_EXPORT(0x02bc02c8, &CameraEventOverwriteFar::enter_);
BOTW_EXPORT(0x02bc0310, &CameraEventOverwriteFar::leave_);
BOTW_EXPORT(0x02bc0344, &CameraEventOverwriteFar::loadParams_);
BOTW_EXPORT(0x02bc07cc, &CameraEventOverwriteFar::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
