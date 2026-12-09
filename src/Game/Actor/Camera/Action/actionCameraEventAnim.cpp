// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventAnim.h"

namespace uking::action {

bool CameraEventAnim::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc00u, 0x10490560u, 0x101b3b6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbfcu, 0x1049055cu, 0x101b3b5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf8u, 0x10490558u, 0x101b3b4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101b3b3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b3ac4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b3ab4u>>(type);
}

BOTW_EXPORT(0x02ba1b94, &CameraEventAnim::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
