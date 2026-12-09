// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventTalkManualCtrlRet.h"

namespace uking::action {

bool CameraEventTalkManualCtrlRet::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc78u, 0x104905dcu, 0x101b95ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fc70u, 0x104905d4u, 0x101b95dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf8u, 0x10490558u, 0x101b95ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101b95bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b95acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b959cu>>(type);
}

BOTW_EXPORT(0x02bcd16c, &CameraEventTalkManualCtrlRet::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
