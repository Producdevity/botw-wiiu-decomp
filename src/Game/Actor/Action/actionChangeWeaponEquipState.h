// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ChangeWeaponEquipState : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mEquipState_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ChangeWeaponEquipState, mEquipState_d, 0x10); }
};
BOTW_CHECK_SIZE(ChangeWeaponEquipState, 0x18);

} // namespace uking::action
