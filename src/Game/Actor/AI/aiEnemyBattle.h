// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyBattle : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;

  protected:
    gptr<const be<s32>> mRetFrmGrdAtkTimer_s{};
    gptr<const be<s32>> mRetFrmGrdAtkPrcTimer_s{};
    gptr<const be<s32>> mRetFrmDmgAtkTimer_s{};
    gptr<const be<s32>> mGlobalNoAtkTime_s{};
    gptr<const be<s32>> mGlobalNoAtkTimeRnd_s{};
    gptr<const be<f32>> mAttackAngle_s{};
    gptr<const be<f32>> mAttackIntervalIntensity_s{};
    gptr<const be<f32>> mDisplayCheckRadius_s{};
    gptr<const be<bool>> mIsUpdateNoticeState_s{};
    gptr<const be<bool>> mIsCheckLineReachable_s{};
    u8 mHasAttackWaitChild{};
    u8 mPad49[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyBattle, mRetFrmGrdAtkTimer_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyBattle, mRetFrmGrdAtkPrcTimer_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyBattle, mRetFrmDmgAtkTimer_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyBattle, mGlobalNoAtkTime_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyBattle, mGlobalNoAtkTimeRnd_s, 0x30);
        BOTW_CHECK_OFFSET(EnemyBattle, mAttackAngle_s, 0x34);
        BOTW_CHECK_OFFSET(EnemyBattle, mAttackIntervalIntensity_s, 0x38);
        BOTW_CHECK_OFFSET(EnemyBattle, mDisplayCheckRadius_s, 0x3c);
        BOTW_CHECK_OFFSET(EnemyBattle, mIsUpdateNoticeState_s, 0x40);
        BOTW_CHECK_OFFSET(EnemyBattle, mIsCheckLineReachable_s, 0x44);
        BOTW_CHECK_OFFSET(EnemyBattle, mHasAttackWaitChild, 0x48);
    }
};
BOTW_CHECK_SIZE(EnemyBattle, 0x4c);

} // namespace uking::ai
