// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCPurchaseMaterial.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCPurchaseMaterial::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d98u, 0x10489d9cu, 0x10084bf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10084be4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10084bd4u>>(type);
}

BOTW_EXPORT(0x0231c460, &constructAction<NPCPurchaseMaterial, 0x10084c38u>);
BOTW_EXPORT(0x0231c4c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231c8b0, &NPCPurchaseMaterial::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
