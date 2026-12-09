// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventReserveConnectTime.h"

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

BOTW_EXPORT(0x02bc6210, &CameraEventReserveConnectTime::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02bc5d88, &CameraEventReserveConnectTime::loadParams_);

} // namespace uking::action
