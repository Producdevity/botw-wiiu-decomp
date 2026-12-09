// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventPermitGfxNear.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool CameraEventPermitGfxNear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc4cu, 0x104905b0u, 0x101b7ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b7ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b7aa0u>>(type);
}

BOTW_EXPORT(0x02bc0ecc, &constructAction<CameraEventPermitGfxNear, 0x101b7af8u>);
BOTW_EXPORT(0x02bc10b0, &CameraEventPermitGfxNear::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02bc116c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
