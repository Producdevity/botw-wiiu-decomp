// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCDeliverHorse.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCDeliverHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489cc0u, 0x10489cc4u, 0x100825b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100825a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10082598u>>(type);
}

BOTW_EXPORT(0x023103ec, &constructAction<NPCDeliverHorse, 0x10082604u>);
BOTW_EXPORT(0x02310450, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02310910, &NPCDeliverHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
