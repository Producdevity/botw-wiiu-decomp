// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwitchPlayerEquipment : public ksys::act::ai::Action {
  public:
    static SwitchPlayerEquipment* construct(SwitchPlayerEquipment* self, const InitArg* arg);

    void enter_();
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mUnequipWeapon_d{};
    gptr<be<bool>> mUnequipShield_d{};
    gptr<be<bool>> mUnequipBow_d{};
    gptr<be<bool>> mUnequipArmorHead_d{};
    gptr<be<bool>> mUnequipArmorUpper_d{};
    gptr<be<bool>> mUnequipArmorLower_d{};
    sead::SafeString mPorchItemName_Weapon_d{};
    sead::SafeString mPorchItemName_Shield_d{};
    sead::SafeString mPorchItemName_Bow_d{};
    sead::SafeString mPorchItemName_ArmorHead_d{};
    sead::SafeString mPorchItemName_ArmorUpper_d{};
    sead::SafeString mPorchItemName_ArmorLower_d{};
    sead::SafeString mPorchItemName_Arrow_d{};
    be<u8> mFlag60{};
    be<u8> mFlag61{};
    u8 mPad62[2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwitchPlayerEquipment, mUnequipWeapon_d, 0x10);
        BOTW_CHECK_OFFSET(SwitchPlayerEquipment, mUnequipShield_d, 0x14);
        BOTW_CHECK_OFFSET(SwitchPlayerEquipment, mUnequipBow_d, 0x18);
        BOTW_CHECK_OFFSET(SwitchPlayerEquipment, mUnequipArmorHead_d, 0x1c);
        BOTW_CHECK_OFFSET(SwitchPlayerEquipment, mUnequipArmorUpper_d, 0x20);
        BOTW_CHECK_OFFSET(SwitchPlayerEquipment, mUnequipArmorLower_d, 0x24);
        BOTW_CHECK_OFFSET(SwitchPlayerEquipment, mPorchItemName_Weapon_d, 0x28);
        BOTW_CHECK_OFFSET(SwitchPlayerEquipment, mPorchItemName_Shield_d, 0x30);
        BOTW_CHECK_OFFSET(SwitchPlayerEquipment, mPorchItemName_Bow_d, 0x38);
        BOTW_CHECK_OFFSET(SwitchPlayerEquipment, mPorchItemName_ArmorHead_d, 0x40);
        BOTW_CHECK_OFFSET(SwitchPlayerEquipment, mPorchItemName_ArmorUpper_d, 0x48);
        BOTW_CHECK_OFFSET(SwitchPlayerEquipment, mPorchItemName_ArmorLower_d, 0x50);
        BOTW_CHECK_OFFSET(SwitchPlayerEquipment, mPorchItemName_Arrow_d, 0x58);
        BOTW_CHECK_OFFSET(SwitchPlayerEquipment, mFlag60, 0x60);
        BOTW_CHECK_OFFSET(SwitchPlayerEquipment, mFlag61, 0x61);
    }
};
BOTW_CHECK_SIZE(SwitchPlayerEquipment, 0x64);

} // namespace uking::action
