// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetAttentionForbidSale.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventSetAttentionForbidSale::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104884d8u, 0x104884dcu, 0x10041bacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10041b9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10041b8cu>>(type);
}

BOTW_EXPORT(0x021b9ae8, &constructAction<EventSetAttentionForbidSale, 0x10041dc0u>);
BOTW_EXPORT(0x021b9b4c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021ba5dc, &EventSetAttentionForbidSale::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
