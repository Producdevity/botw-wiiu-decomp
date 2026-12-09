// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwitchPlayerEquipment.h"

namespace uking::action {

bool SwitchPlayerEquipment::init_(sead::Heap* heap) { return true; }

void SwitchPlayerEquipment::leave_() {}

void SwitchPlayerEquipment::loadParams_() {
    getDynamicParam(&mUnequipWeapon_d, "UnequipWeapon");
    getDynamicParam(&mUnequipShield_d, "UnequipShield");
    getDynamicParam(&mUnequipBow_d, "UnequipBow");
    getDynamicParam(&mUnequipArmorHead_d, "UnequipArmorHead");
    getDynamicParam(&mUnequipArmorUpper_d, "UnequipArmorUpper");
    getDynamicParam(&mUnequipArmorLower_d, "UnequipArmorLower");
    getDynamicParam(&mPorchItemName_Weapon_d, "PorchItemName_Weapon");
    getDynamicParam(&mPorchItemName_Shield_d, "PorchItemName_Shield");
    getDynamicParam(&mPorchItemName_Bow_d, "PorchItemName_Bow");
    getDynamicParam(&mPorchItemName_ArmorHead_d, "PorchItemName_ArmorHead");
    getDynamicParam(&mPorchItemName_ArmorUpper_d, "PorchItemName_ArmorUpper");
    getDynamicParam(&mPorchItemName_ArmorLower_d, "PorchItemName_ArmorLower");
    getDynamicParam(&mPorchItemName_Arrow_d, "PorchItemName_Arrow");
}

bool SwitchPlayerEquipment::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ab14u, 0x1048ab18u, 0x100ae3e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ae3d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ae3c8u>>(type);
}

BOTW_EXPORT(0x02415590, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024155e4, &SwitchPlayerEquipment::init_);
BOTW_EXPORT(0x024160f8, &SwitchPlayerEquipment::leave_);
BOTW_EXPORT(0x024160fc, &SwitchPlayerEquipment::loadParams_);
BOTW_EXPORT(0x02417670, &SwitchPlayerEquipment::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
