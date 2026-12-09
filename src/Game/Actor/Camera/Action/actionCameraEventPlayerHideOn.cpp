// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventPlayerHideOn.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool CameraEventPlayerHideOn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc54u, 0x104905b8u, 0x101b7d70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b7d60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b7d50u>>(type);
}

BOTW_EXPORT(0x02bc14b4, &constructAction<CameraEventPlayerHideOn, 0x101b7da8u>);
BOTW_EXPORT(0x02bc1698, &CameraEventPlayerHideOn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02bc1754, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
