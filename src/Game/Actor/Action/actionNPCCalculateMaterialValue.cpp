// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCCalculateMaterialValue.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCCalculateMaterialValue::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ca0u, 0x10489ca4u, 0x10082034u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10082024u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10082014u>>(type);
}

BOTW_EXPORT(0x0230eb48, &constructAction<NPCCalculateMaterialValue, 0x1008206cu>);
BOTW_EXPORT(0x0230ebac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0230ef24, &NPCCalculateMaterialValue::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
