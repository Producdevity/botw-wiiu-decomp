// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraHorseLockOnEmpty.h"

namespace uking::action {

bool CameraHorseLockOnEmpty::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc88u, 0x104905ecu, 0x101ba13cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101ba12cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ba10cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ba0fcu>>(type);
}

BOTW_EXPORT(0x02bd5434, &CameraHorseLockOnEmpty::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
