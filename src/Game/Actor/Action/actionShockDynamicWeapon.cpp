// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShockDynamicWeapon.h"

namespace uking::action {

bool ShockDynamicWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a5d4u, 0x1048a5d8u, 0x1009d67cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a5d0u, 0x1048a5ccu, 0x1009d66cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009d65cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009d64cu>>(type);
}

void ShockDynamicWeapon::loadParams_() {
    botw::abi::call<void>(0x023ada48u, this);
    getDynamicParam(&mDropWeapon_d, "DropWeapon");
    getDynamicParam(&mDropDir_d, "DropDir");
}

BOTW_EXPORT(0x023ae434, &ShockDynamicWeapon::loadParams_);
BOTW_EXPORT(0x023aed6c, &ShockDynamicWeapon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
