// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCPurchase.h"

namespace uking::action {

bool NPCPurchase::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d88u, 0x10489d8cu, 0x1008496cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008494cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008493cu>>(type);
}

BOTW_EXPORT(0x0231b998, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231bd64, &NPCPurchase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
