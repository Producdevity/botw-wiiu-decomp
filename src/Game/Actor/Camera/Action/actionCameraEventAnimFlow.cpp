// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventAnimFlow.h"

namespace uking::action {

bool CameraEventAnimFlow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc08u, 0x1049056cu, 0x101b469cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fc04u, 0x10490568u, 0x101b468cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbfcu, 0x1049055cu, 0x101b467cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf8u, 0x10490558u, 0x101b466cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101b465cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b45e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b45d4u>>(type);
}

BOTW_EXPORT(0x02ba75f0, &CameraEventAnimFlow::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
