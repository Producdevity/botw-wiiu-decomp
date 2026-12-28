// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiEnemyBattle.h"

namespace uking::ai {

class ShootingEnemyBattle : public EnemyBattle {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mOutScreenAttackNum_s{};
    gptr<const be<f32>> mOutScreenDist_s{};
    gptr<const be<f32>> mOutScrnAtkOffset_s{};
    gptr<const be<f32>> mOutScrnAtkOffsetY_s{};
    be<u32> mField5c{};
    u8 mField60{};
    BOTW_PAD(0x61, 0x03);
    sead::Vector3f mOffset64{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ShootingEnemyBattle, mOutScreenAttackNum_s, 0x4c);
        BOTW_CHECK_OFFSET(ShootingEnemyBattle, mOutScreenDist_s, 0x50);
        BOTW_CHECK_OFFSET(ShootingEnemyBattle, mOutScrnAtkOffset_s, 0x54);
        BOTW_CHECK_OFFSET(ShootingEnemyBattle, mOutScrnAtkOffsetY_s, 0x58);
        BOTW_CHECK_OFFSET(ShootingEnemyBattle, mField5c, 0x5c);
        BOTW_CHECK_OFFSET(ShootingEnemyBattle, mField60, 0x60);
        BOTW_CHECK_OFFSET(ShootingEnemyBattle, mOffset64, 0x64);
    }
};
BOTW_CHECK_SIZE(ShootingEnemyBattle, 0x70);

} // namespace uking::ai
