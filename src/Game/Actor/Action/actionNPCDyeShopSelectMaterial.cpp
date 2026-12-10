// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCDyeShopSelectMaterial.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool NPCDyeShopSelectMaterial::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ce0u, 0x10489ce4u, 0x10082b28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10082b18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10082b08u>>(type);
}

void NPCDyeShopSelectMaterial::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02e1aa0cu, nullptr, 0u);
    u32 res_1 = botw::abi::call<u32>(0x03075f54u);
    if (res_1 == 0) {
        detail::writeField<u32>(this, 0x10, static_cast<u32>(0u));
        botw::abi::call<void>(0x03075f34u, res_1);
        return;
    }
    botw::abi::call<void>(0x03075f7cu, res_1);
}

BOTW_EXPORT(0x02311a40, &NPCDyeShopSelectMaterial::enter_);
BOTW_EXPORT(0x023119e4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02311ec4, &NPCDyeShopSelectMaterial::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
