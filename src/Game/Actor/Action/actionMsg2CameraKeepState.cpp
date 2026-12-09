// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMsg2CameraKeepState.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Msg2CameraKeepState::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b58u, 0x10489b5cu, 0x1007e498u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007e488u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007e478u>>(type);
}

BOTW_EXPORT(0x02301170, &constructAction<Msg2CameraKeepState, 0x1007e4b0u>);
BOTW_EXPORT(0x02301348, &Msg2CameraKeepState::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02301404, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
