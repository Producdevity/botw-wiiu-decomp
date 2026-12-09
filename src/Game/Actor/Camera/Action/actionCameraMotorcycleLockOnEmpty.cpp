// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraMotorcycleLockOnEmpty.h"

namespace uking::action {

bool CameraMotorcycleLockOnEmpty::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcb4u, 0x10490614u, 0x101bb478u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101bb468u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101bb448u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101bb438u>>(type);
}

BOTW_EXPORT(0x02be4274, &CameraMotorcycleLockOnEmpty::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
