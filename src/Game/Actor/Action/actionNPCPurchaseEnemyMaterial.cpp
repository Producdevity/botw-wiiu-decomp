// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCPurchaseEnemyMaterial.h"

namespace uking::action {

bool NPCPurchaseEnemyMaterial::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d90u, 0x10489d94u, 0x10084ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10084aa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10084a90u>>(type);
}

BOTW_EXPORT(0x0231be9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231c3a4, &NPCPurchaseEnemyMaterial::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
