// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinBattle : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mTiredTime_s{};
    gptr<const be<f32>> mWarpDist_s{};
    gptr<const be<f32>> mBattleBaseDist_s{};
    gptr<const be<f32>> mFirstAttackResetDist_s{};
    gptr<const be<f32>> mBattleDistOutDist_s{};
    gptr<const be<f32>> mFirstAttackAngle_s{};
    gptr<const be<f32>> mTiredDist_s{};
    gptr<const be<f32>> mFirstAttackDist_s{};
    gptr<const be<f32>> mNearTiredOffset_s{};
    gptr<const be<f32>> mTerritoryArea_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBattle, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(AssassinBattle, mTiredTime_s, 0x24);
        BOTW_CHECK_OFFSET(AssassinBattle, mWarpDist_s, 0x28);
        BOTW_CHECK_OFFSET(AssassinBattle, mBattleBaseDist_s, 0x2c);
        BOTW_CHECK_OFFSET(AssassinBattle, mFirstAttackResetDist_s, 0x30);
        BOTW_CHECK_OFFSET(AssassinBattle, mBattleDistOutDist_s, 0x34);
        BOTW_CHECK_OFFSET(AssassinBattle, mFirstAttackAngle_s, 0x38);
        BOTW_CHECK_OFFSET(AssassinBattle, mTiredDist_s, 0x3c);
        BOTW_CHECK_OFFSET(AssassinBattle, mFirstAttackDist_s, 0x40);
        BOTW_CHECK_OFFSET(AssassinBattle, mNearTiredOffset_s, 0x44);
        BOTW_CHECK_OFFSET(AssassinBattle, mTerritoryArea_m, 0x48);
    }
};
BOTW_CHECK_SIZE(AssassinBattle, 0x4c);

} // namespace uking::ai
