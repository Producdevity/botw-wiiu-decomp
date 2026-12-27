// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyFindHorseRideTarget : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    void calc_();

  protected:
    gptr<const be<s32>> mSurpriseAttackPer_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mLostTimer_s{};
    gptr<const be<s32>> mChaseTime_s{};
    gptr<const be<f32>> mSurpriseAttackRange_s{};
    gptr<const be<f32>> mAttackRange_s{};
    gptr<const be<f32>> mAttackVMin_s{};
    gptr<const be<f32>> mAttackVMax_s{};
    gptr<const be<f32>> mLostVMin_s{};
    gptr<const be<f32>> mLostVMax_s{};
    gptr<const be<f32>> mLostRange_s{};
    gptr<const be<f32>> mAttackTargetSpeed_s{};
    gptr<const be<f32>> mReChaseDist_s{};
    be<f32> mLostTimer{};
    be<s32> mLostTimeMin{};
    be<s32> mLostTimeMax{};
    be<f32> mChaseTimer{};
    be<f32> mTimer64{};
    be<u32> mFlags68{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mSurpriseAttackPer_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mWeaponIdx_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mLostTimer_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mChaseTime_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mSurpriseAttackRange_s, 0x30);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mAttackRange_s, 0x34);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mAttackVMin_s, 0x38);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mAttackVMax_s, 0x3c);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mLostVMin_s, 0x40);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mLostVMax_s, 0x44);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mLostRange_s, 0x48);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mAttackTargetSpeed_s, 0x4c);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mReChaseDist_s, 0x50);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mLostTimer, 0x54);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mLostTimeMin, 0x58);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mLostTimeMax, 0x5c);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mChaseTimer, 0x60);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mTimer64, 0x64);
        BOTW_CHECK_OFFSET(EnemyFindHorseRideTarget, mFlags68, 0x68);
    }
};
BOTW_CHECK_SIZE(EnemyFindHorseRideTarget, 0x6c);

} // namespace uking::ai
