// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraWaterRemainsHowling.h"

namespace uking::action {

bool CameraWaterRemainsHowling::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcdcu, 0x10490634u, 0x101bd0e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101bd0d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101bd0c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101bd0b8u>>(type);
}

BOTW_EXPORT(0x02bfaac4, &CameraWaterRemainsHowling::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
