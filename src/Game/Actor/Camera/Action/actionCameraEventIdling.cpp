// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventIdling.h"

namespace uking::action {

bool CameraEventIdling::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc20u, 0x10490584u, 0x101b59e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf8u, 0x10490558u, 0x101b59d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101b59c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b59b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b59a0u>>(type);
}

BOTW_EXPORT(0x02baadb8, &CameraEventIdling::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
