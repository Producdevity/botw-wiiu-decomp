// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventOverwriteFar.h"

namespace uking::action {

bool CameraEventOverwriteFar::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc44u, 0x104905a8u, 0x101b7824u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b7814u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b7804u>>(type);
}

void CameraEventOverwriteFar::loadParams_() { getDynamicParam(&mFar_d, "Far"); }

BOTW_EXPORT(0x02bc0344, &CameraEventOverwriteFar::loadParams_);
BOTW_EXPORT(0x02bc07cc, &CameraEventOverwriteFar::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
