// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventMovePosFlow.h"

namespace uking::action {

bool CameraEventMovePosFlow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc3cu, 0x104905a0u, 0x101b7194u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fc34u, 0x10490598u, 0x101b7184u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf8u, 0x10490558u, 0x101b7174u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101b7164u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b7154u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b7074u>>(type);
}

BOTW_EXPORT(0x02bbd9d4, &CameraEventMovePosFlow::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
