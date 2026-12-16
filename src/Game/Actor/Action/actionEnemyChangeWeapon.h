// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EnemyChangeWeapon : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mEquipWeaponBufIndex_a{};
    gptr<void> mPriestBossMetaAIUnit_a{};
    BOTW_PAD(0x18, 0x44);
    be<s32> mSelectedWeaponSlot{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyChangeWeapon, mEquipWeaponBufIndex_a, 0x10);
        BOTW_CHECK_OFFSET(EnemyChangeWeapon, mPriestBossMetaAIUnit_a, 0x14);
        BOTW_CHECK_OFFSET(EnemyChangeWeapon, mSelectedWeaponSlot, 0x5c);
    }
};
BOTW_CHECK_SIZE(EnemyChangeWeapon, 0x60);

} // namespace uking::action
