// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceChangeAction.h"

namespace uking::action {

void ForceChangeAction::loadParams_() { getStaticParam(&mTree_s, "Tree"); }

bool ForceChangeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdb0u, 0x104925e8u, 0x10281c94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10281c84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10281c74u>>(type);
}

BOTW_EXPORT(0x03114d14, &ForceChangeAction::loadParams_);
BOTW_EXPORT(0x0311500c, &ForceChangeAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x031150d0, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
