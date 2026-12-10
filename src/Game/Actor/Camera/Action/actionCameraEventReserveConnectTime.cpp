// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventReserveConnectTime.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool CameraEventReserveConnectTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc64u, 0x104905c8u, 0x101b8760u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b8750u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b8740u>>(type);
}

void CameraEventReserveConnectTime::loadParams_() {
    getDynamicParam(&mInterpolateTime_d, "InterpolateTime");
}

bool CameraEventReserveConnectTime::oneShot_() {
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::fieldPtr(this, 0x10));
    if (res_1 != 0) {
        f32 fval_2 = detail::readField<f32>(detail::ptrOf(mInterpolateTime_d), 0x0);
        botw::abi::call<void>(0x02c1081cu, (res_1 + 0x550u), fval_2);
        return true;
    }
    return false;
}

BOTW_EXPORT(0x02bc5d24, &CameraEventReserveConnectTime::oneShot_);
BOTW_EXPORT(0x02bc6210, &CameraEventReserveConnectTime::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02bc5d88, &CameraEventReserveConnectTime::loadParams_);

} // namespace uking::action
