// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMsg2CameraResetNoConnect.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Msg2CameraResetNoConnect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b70u, 0x10489b74u, 0x1007e854u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007e844u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007e834u>>(type);
}

BOTW_EXPORT(0x02301da0, &constructAction<Msg2CameraResetNoConnect, 0x1007e86cu>);
BOTW_EXPORT(0x02301f6c, &Msg2CameraResetNoConnect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02302028, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
