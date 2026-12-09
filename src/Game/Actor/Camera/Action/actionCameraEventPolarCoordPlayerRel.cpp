// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventPolarCoordPlayerRel.h"

namespace uking::action {

bool CameraEventPolarCoordPlayerRel::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc60u, 0x104905c4u, 0x101b8434u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fc5cu, 0x104905c0u, 0x101b8424u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fc58u, 0x104905bcu, 0x101b8414u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf8u, 0x10490558u, 0x101b8404u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101b83f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b83e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b83d4u>>(type);
}

BOTW_EXPORT(0x02bc5ad4, &CameraEventPolarCoordPlayerRel::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
