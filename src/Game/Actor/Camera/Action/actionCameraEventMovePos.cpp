// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventMovePos.h"

namespace uking::action {

bool CameraEventMovePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc38u, 0x1049059cu, 0x101b69c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fc34u, 0x10490598u, 0x101b69b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf8u, 0x10490558u, 0x101b69a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101b6994u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b6984u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b68a4u>>(type);
}

BOTW_EXPORT(0x02bb5e1c, &CameraEventMovePos::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
