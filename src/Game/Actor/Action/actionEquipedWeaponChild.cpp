// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedWeaponChild.h"

namespace uking::action {

void EquipedWeaponChild::loadParams_() {
    botw::abi::call<void>(0x032613e4u, this); // base::loadParams_
    getStaticParam(&mIsChangeScale_s, "IsChangeScale");
}

bool EquipedWeaponChild::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd40u, 0x1049291cu, 0x1029ab94u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879f8u, 0x104879fcu, 0x1029ab84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029ab64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029ab54u>>(type);
}

BOTW_EXPORT(0x03268d38, &EquipedWeaponChild::loadParams_);

BOTW_EXPORT(0x03268ed4, &EquipedWeaponChild::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
