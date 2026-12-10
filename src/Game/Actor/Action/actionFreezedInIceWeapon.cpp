// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreezedInIceWeapon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FreezedInIceWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488edcu, 0x10488ee0u, 0x1005d36cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488ed4u, 0x10488ed8u, 0x1005d35cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005d34cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005d33cu>>(type);
}

void FreezedInIceWeapon::loadParams_() { botw::abi::tail_call<void>(0x03269ec0u, this); }

BOTW_EXPORT(0x02232d80, &FreezedInIceWeapon::loadParams_);
BOTW_EXPORT(0x02232bcc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02232e64, &FreezedInIceWeapon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02232b68,
            &constructActionWithPad<FreezedInIceWeapon, 0x1005d398u, 0x03269c7cu, 0x0u>);

} // namespace uking::action
