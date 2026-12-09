// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIdleAction.h"

namespace uking::action {

void IdleAction::loadParams_() { getDynamicParam(&mDisablePhysics_d, "DisablePhysics"); }

bool IdleAction::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe04u, 0x104925ecu, 0x10281e40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10281e30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10281e20u>>(type);
}

BOTW_EXPORT(0x031151ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03115708, &IdleAction::loadParams_);
BOTW_EXPORT(0x031161fc, &IdleAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
