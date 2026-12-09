// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetEnableRayHit.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetEnableRayHit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4acu, 0x1048a4b0u, 0x1009a6acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009a69cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009a68cu>>(type);
}

BOTW_EXPORT(0x023a22ec, &constructAction<SetEnableRayHit, 0x1009a6c4u>);
BOTW_EXPORT(0x023a2350, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a2558, &SetEnableRayHit::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
