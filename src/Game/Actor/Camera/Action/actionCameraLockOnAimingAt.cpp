// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraLockOnAimingAt.h"

namespace uking::action {

bool CameraLockOnAimingAt::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fca8u, 0x104905fcu, 0x101ba830u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101ba820u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ba800u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ba7f0u>>(type);
}

BOTW_EXPORT(0x02bd857c, &CameraLockOnAimingAt::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
