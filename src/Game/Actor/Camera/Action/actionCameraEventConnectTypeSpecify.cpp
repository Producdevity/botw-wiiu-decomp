// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventConnectTypeSpecify.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool CameraEventConnectTypeSpecify::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc14u, 0x10490578u, 0x101b5128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b5108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b50f8u>>(type);
}

BOTW_EXPORT(0x02ba88fc, &constructAction<CameraEventConnectTypeSpecify, 0x101b5150u>);
BOTW_EXPORT(0x02ba8ae0, &CameraEventConnectTypeSpecify::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ba8b9c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
