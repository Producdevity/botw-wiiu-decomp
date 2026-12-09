// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventLook.h"

namespace uking::action {

bool CameraEventLook::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc28u, 0x1049058cu, 0x101b5cb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fc24u, 0x10490588u, 0x101b5ca0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf8u, 0x10490558u, 0x101b5c90u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101b5c80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b5bf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b5b80u>>(type);
}

BOTW_EXPORT(0x02bac2c0, &CameraEventLook::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
