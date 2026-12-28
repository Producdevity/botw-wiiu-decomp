// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class BreathAttackEnemyBattle : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mEnlargeTime_s{};
    gptr<const be<f32>> mAttackAngle_s{};
    gptr<const be<f32>> mAttackRatio_s{};
    gptr<const be<f32>> mBreathSize_s{};
    gptr<const be<f32>> mAttackIntervalIntensity_s{};
    gptr<const be<s32>> mGlobalNoAtkTime_s{};
    gptr<const be<bool>> mIsEndAfterAttack_s{};
    gptr<const be<bool>> mIsDeleteBreath_s{};
    gptr<const be<bool>> mIsUpdateNoticeState_s{};
    sead::SafeString mBreathName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BreathAttackEnemyBattle, mEnlargeTime_s, 0x20);
        BOTW_CHECK_OFFSET(BreathAttackEnemyBattle, mAttackAngle_s, 0x24);
        BOTW_CHECK_OFFSET(BreathAttackEnemyBattle, mAttackRatio_s, 0x28);
        BOTW_CHECK_OFFSET(BreathAttackEnemyBattle, mBreathSize_s, 0x2c);
        BOTW_CHECK_OFFSET(BreathAttackEnemyBattle, mAttackIntervalIntensity_s, 0x30);
        BOTW_CHECK_OFFSET(BreathAttackEnemyBattle, mGlobalNoAtkTime_s, 0x34);
        BOTW_CHECK_OFFSET(BreathAttackEnemyBattle, mIsEndAfterAttack_s, 0x38);
        BOTW_CHECK_OFFSET(BreathAttackEnemyBattle, mIsDeleteBreath_s, 0x3c);
        BOTW_CHECK_OFFSET(BreathAttackEnemyBattle, mIsUpdateNoticeState_s, 0x40);
        BOTW_CHECK_OFFSET(BreathAttackEnemyBattle, mBreathName_s, 0x44);
    }
};
BOTW_CHECK_SIZE(BreathAttackEnemyBattle, 0x4c);

} // namespace uking::ai
