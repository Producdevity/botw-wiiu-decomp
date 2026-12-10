// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCPurchaseEnemyMaterial.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool NPCPurchaseEnemyMaterial::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d90u, 0x10489d94u, 0x10084ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10084aa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10084a90u>>(type);
}

void NPCPurchaseEnemyMaterial::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02e1aa0cu, nullptr, 0u);
    u32 res_1 = botw::abi::call<u32>(0x03075dd8u);
    if (res_1 != 0) {
        botw::abi::call<void>(0x03075c08u, res_1);
        return;
    }
    detail::writeField<u32>(this, 0x10, static_cast<u32>(0u));
    botw::abi::call<void>(0x03075d8cu, res_1);
}

BOTW_EXPORT(0x0231bef8, &NPCPurchaseEnemyMaterial::enter_);
BOTW_EXPORT(0x0231be9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231c3a4, &NPCPurchaseEnemyMaterial::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
