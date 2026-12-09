// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetInstantTemperture.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetInstantTemperture::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a50cu, 0x1048a510u, 0x1009b898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009b888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009b878u>>(type);
}

BOTW_EXPORT(0x023a6c48, &constructAction<SetInstantTemperture, 0x1009b8b0u>);
BOTW_EXPORT(0x023a6cac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a6e48, &SetInstantTemperture::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
