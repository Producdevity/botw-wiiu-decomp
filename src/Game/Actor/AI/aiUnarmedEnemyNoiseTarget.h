// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class UnarmedEnemyNoiseTarget : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<s32>> mLostTime_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mLostRange_s{};
    gptr<const be<f32>> mLostVMin_s{};
    gptr<const be<f32>> mLostVMax_s{};
    gptr<const be<f32>> mSearchWeaponDist_s{};
    gptr<const be<f32>> mSearchBaseWeaponDist_s{};
    gptr<const be<f32>> mAbsorpDist_s{};
    gptr<const be<f32>> mFarDist_s{};
    gptr<const be<s32>> mRepathTime_s{};
    gptr<const be<f32>> mSearchWeaponTargetDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(UnarmedEnemyNoiseTarget, mLostTime_s, 0x3c);
        BOTW_CHECK_OFFSET(UnarmedEnemyNoiseTarget, mWeaponIdx_s, 0x40);
        BOTW_CHECK_OFFSET(UnarmedEnemyNoiseTarget, mLostRange_s, 0x44);
        BOTW_CHECK_OFFSET(UnarmedEnemyNoiseTarget, mLostVMin_s, 0x48);
        BOTW_CHECK_OFFSET(UnarmedEnemyNoiseTarget, mLostVMax_s, 0x4c);
        BOTW_CHECK_OFFSET(UnarmedEnemyNoiseTarget, mSearchWeaponDist_s, 0x50);
        BOTW_CHECK_OFFSET(UnarmedEnemyNoiseTarget, mSearchBaseWeaponDist_s, 0x54);
        BOTW_CHECK_OFFSET(UnarmedEnemyNoiseTarget, mAbsorpDist_s, 0x58);
        BOTW_CHECK_OFFSET(UnarmedEnemyNoiseTarget, mFarDist_s, 0x5c);
        BOTW_CHECK_OFFSET(UnarmedEnemyNoiseTarget, mRepathTime_s, 0x60);
        BOTW_CHECK_OFFSET(UnarmedEnemyNoiseTarget, mSearchWeaponTargetDist_s, 0x64);
        BOTW_CHECK_OFFSET(UnarmedEnemyNoiseTarget, mTargetPos_d, 0x68);
    }
};
BOTW_CHECK_SIZE(UnarmedEnemyNoiseTarget, 0x6c);

} // namespace uking::ai
