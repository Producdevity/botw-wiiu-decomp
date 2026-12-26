// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMsg2CameraReset.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Msg2CameraReset::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b60u, 0x10489b64u, 0x1007e5d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007e5c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007e5b0u>>(type);
}

bool Msg2CameraReset::oneShot_() {
    actor::ActorAccess camera;
    botw::abi::call<void>(0x02e65cc4u, camera.ptr());
    if (camera.hasProc()) {
        botw::GuestLocal<be<u32>> message(0x8800008u);
        auto* link = botw::abi::call<void*>(0x030e0414u, camera.ptr());
        botw::abi::call<void>(0x030e9a28u, this, link, message.ptr(), nullptr);
    }
    return true;
}

BOTW_EXPORT(0x02301458, &constructAction<Msg2CameraReset, 0x1007e5e8u>);
BOTW_EXPORT(0x02301630, &Msg2CameraReset::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023016ec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023014bc, &Msg2CameraReset::oneShot_);

} // namespace uking::action
