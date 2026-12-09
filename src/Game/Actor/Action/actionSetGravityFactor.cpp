// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetGravityFactor.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SetGravityFactor::loadParams_() { getStaticParam(&mValue_s, "Value"); }

bool SetGravityFactor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4ecu, 0x1048a4f0u, 0x1009b478u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009b468u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009b458u>>(type);
}

BOTW_EXPORT(0x023a6244, &constructAction<SetGravityFactor, 0x1009b498u>);
BOTW_EXPORT(0x023a62b0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a6364, &SetGravityFactor::loadParams_);
BOTW_EXPORT(0x023a6484, &SetGravityFactor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
