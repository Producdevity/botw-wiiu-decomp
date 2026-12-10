// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventOverwriteNear.h"

namespace uking::action {

bool CameraEventOverwriteNear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc48u, 0x104905acu, 0x101b7970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b7960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b7950u>>(type);
}

void CameraEventOverwriteNear::loadParams_() { getDynamicParam(&mNear_d, "Near"); }

BOTW_EXPORT(0x02bc0988, &CameraEventOverwriteNear::loadParams_);
BOTW_EXPORT(0x02bc0e10, &CameraEventOverwriteNear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
