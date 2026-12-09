// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventPlayerHideOff.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool CameraEventPlayerHideOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc50u, 0x104905b4u, 0x101b7c18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b7c08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b7bf8u>>(type);
}

BOTW_EXPORT(0x02bc11c0, &constructAction<CameraEventPlayerHideOff, 0x101b7c50u>);
BOTW_EXPORT(0x02bc13a4, &CameraEventPlayerHideOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02bc1460, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
