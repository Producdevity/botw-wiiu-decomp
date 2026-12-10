// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCDyeShopCloseMaterial.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCDyeShopCloseMaterial::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489cd0u, 0x10489cd4u, 0x10082868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10082858u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10082848u>>(type);
}

bool NPCDyeShopCloseMaterial::oneShot_() {
    u32 res_1 = botw::abi::call<u32>(0x03075f54u, this);
    if (res_1 == 0) {
        return true;
    }
    botw::abi::call<void>(0x03075f90u, res_1);
    return true;
}

BOTW_EXPORT(0x02310f0c, &NPCDyeShopCloseMaterial::oneShot_);
BOTW_EXPORT(0x02310e54, &constructAction<NPCDyeShopCloseMaterial, 0x1008288cu>);
BOTW_EXPORT(0x02310eb8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02311200, &NPCDyeShopCloseMaterial::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
