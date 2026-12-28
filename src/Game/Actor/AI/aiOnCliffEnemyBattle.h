// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class OnCliffEnemyBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mLostCounter_s{};
    gptr<const be<f32>> mAttackDist_s{};
    gptr<const be<f32>> mAttackAngleH_s{};
    gptr<const be<f32>> mAttackAngleVMax_s{};
    gptr<const be<f32>> mAttackAngleVMin_s{};
    gptr<const be<f32>> mAttackIntervalIntensity_s{};
    be<f32> mLostTimer{};
    be<s32> mLostCounterMin{};
    be<s32> mLostCounterMax{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OnCliffEnemyBattle, mLostCounter_s, 0x20);
        BOTW_CHECK_OFFSET(OnCliffEnemyBattle, mAttackDist_s, 0x24);
        BOTW_CHECK_OFFSET(OnCliffEnemyBattle, mAttackAngleH_s, 0x28);
        BOTW_CHECK_OFFSET(OnCliffEnemyBattle, mAttackAngleVMax_s, 0x2c);
        BOTW_CHECK_OFFSET(OnCliffEnemyBattle, mAttackAngleVMin_s, 0x30);
        BOTW_CHECK_OFFSET(OnCliffEnemyBattle, mAttackIntervalIntensity_s, 0x34);
        BOTW_CHECK_OFFSET(OnCliffEnemyBattle, mLostTimer, 0x38);
        BOTW_CHECK_OFFSET(OnCliffEnemyBattle, mLostCounterMin, 0x3c);
        BOTW_CHECK_OFFSET(OnCliffEnemyBattle, mLostCounterMax, 0x40);
    }
};
BOTW_CHECK_SIZE(OnCliffEnemyBattle, 0x44);

} // namespace uking::ai
