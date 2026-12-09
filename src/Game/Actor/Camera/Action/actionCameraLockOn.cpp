// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraLockOn.h"

namespace uking::action {

bool CameraLockOn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fca4u, 0x104905f8u, 0x101ba5d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fc90u, 0x104905f4u, 0x101ba5c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101ba5b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ba5a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ba590u>>(type);
}

BOTW_EXPORT(0x02bd609c, &CameraLockOn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
