// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCDyeShopSelectMaterial.h"

namespace uking::action {

bool NPCDyeShopSelectMaterial::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ce0u, 0x10489ce4u, 0x10082b28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10082b18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10082b08u>>(type);
}

BOTW_EXPORT(0x023119e4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02311ec4, &NPCDyeShopSelectMaterial::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
