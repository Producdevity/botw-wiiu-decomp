// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventSavePoint.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool CameraEventSavePoint::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fc68u, 0x104905ccu, 0x101b88c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbdcu, 0x10490534u, 0x101b88b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b88a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b8898u>>(type);
}

bool CameraEventSavePoint::oneShot_() {
    botw::abi::call<void>(0x02bc6348u, this);
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::fieldPtr(this, 0x10));
    if (res_1 != 0) {
        u8 val_2 = detail::readField<u8>(this, 0x2c);
        botw::abi::call<void>(0x02c09778u, res_1, val_2);
        return true;
    }
    return false;
}

BOTW_EXPORT(0x02bc6398, &CameraEventSavePoint::oneShot_);
BOTW_EXPORT(0x02bc65b4, &CameraEventSavePoint::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
