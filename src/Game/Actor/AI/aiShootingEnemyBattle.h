// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ShootingEnemyBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<s32>> mOutScreenAttackNum_s{};
    gptr<const be<f32>> mOutScreenDist_s{};
    gptr<const be<f32>> mOutScrnAtkOffset_s{};
    gptr<const be<f32>> mOutScrnAtkOffsetY_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ShootingEnemyBattle, mOutScreenAttackNum_s, 0x4c);
        BOTW_CHECK_OFFSET(ShootingEnemyBattle, mOutScreenDist_s, 0x50);
        BOTW_CHECK_OFFSET(ShootingEnemyBattle, mOutScrnAtkOffset_s, 0x54);
        BOTW_CHECK_OFFSET(ShootingEnemyBattle, mOutScrnAtkOffsetY_s, 0x58);
    }
};
BOTW_CHECK_SIZE(ShootingEnemyBattle, 0x5c);

} // namespace uking::ai
