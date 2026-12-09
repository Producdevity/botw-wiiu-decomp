// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseRideEnemyBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mAttackRadius_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRideEnemyBattle, mWeaponIdx_s, 0x4c);
        BOTW_CHECK_OFFSET(HorseRideEnemyBattle, mAttackRadius_s, 0x50);
    }
};
BOTW_CHECK_SIZE(HorseRideEnemyBattle, 0x54);

} // namespace uking::ai
