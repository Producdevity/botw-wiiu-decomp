// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventAnimFlowAbs.h"

namespace uking::action {

bool CameraEventAnimFlowAbs::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc0cu, 0x10490570u, 0x101b498cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fc04u, 0x10490568u, 0x101b496cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbfcu, 0x1049055cu, 0x101b495cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf8u, 0x10490558u, 0x101b494cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101b493cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b492cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b491cu>>(type);
}

BOTW_EXPORT(0x02ba7a0c, &CameraEventAnimFlowAbs::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
