// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventLookDirect.h"

namespace uking::action {

bool CameraEventLookDirect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc2cu, 0x10490590u, 0x101b6388u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fc24u, 0x10490588u, 0x101b6378u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf8u, 0x10490558u, 0x101b6368u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101b6358u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b6348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b6338u>>(type);
}

BOTW_EXPORT(0x02baf5e8, &CameraEventLookDirect::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
