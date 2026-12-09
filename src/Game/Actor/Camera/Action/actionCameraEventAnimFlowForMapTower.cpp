// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventAnimFlowForMapTower.h"

namespace uking::action {

bool CameraEventAnimFlowForMapTower::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc10u, 0x10490574u, 0x101b4eccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fc08u, 0x1049056cu, 0x101b4ebcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fc04u, 0x10490568u, 0x101b4eacu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbfcu, 0x1049055cu, 0x101b4e9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf8u, 0x10490558u, 0x101b4e8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101b4e7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b4e6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b4df4u>>(type);
}

BOTW_EXPORT(0x02ba86f8, &CameraEventAnimFlowForMapTower::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
