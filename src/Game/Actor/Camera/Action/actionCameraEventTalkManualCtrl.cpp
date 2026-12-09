// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventTalkManualCtrl.h"

namespace uking::action {

bool CameraEventTalkManualCtrl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc74u, 0x104905d8u, 0x101b902cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fc70u, 0x104905d4u, 0x101b901cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf8u, 0x10490558u, 0x101b900cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101b8ffcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b8fecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b8fdcu>>(type);
}

BOTW_EXPORT(0x02bca6ac, &CameraEventTalkManualCtrl::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
