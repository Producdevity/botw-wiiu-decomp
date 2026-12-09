// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyBattleWithAreaCheck : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mAttackVMin_s{};
    gptr<const be<f32>> mAttackVMax_s{};
    gptr<const be<f32>> mAttackFar_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyBattleWithAreaCheck, mWeaponIdx_s, 0x4c);
        BOTW_CHECK_OFFSET(EnemyBattleWithAreaCheck, mAttackVMin_s, 0x50);
        BOTW_CHECK_OFFSET(EnemyBattleWithAreaCheck, mAttackVMax_s, 0x54);
        BOTW_CHECK_OFFSET(EnemyBattleWithAreaCheck, mAttackFar_s, 0x58);
    }
};
BOTW_CHECK_SIZE(EnemyBattleWithAreaCheck, 0x5c);

} // namespace uking::ai
