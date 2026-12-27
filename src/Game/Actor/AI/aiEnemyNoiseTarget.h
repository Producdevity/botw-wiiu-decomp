// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyNoiseTarget : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    void leave_();

  protected:
    gptr<be<bool>> mIsTrgChangeUnderWaterState_a{};
    gptr<const be<s32>> mLostTime_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mRerouteTimeMin_s{};
    gptr<const be<s32>> mRerouteTimeMax_s{};
    gptr<const be<f32>> mNearDist_s{};
    gptr<const be<f32>> mFarDist_s{};
    gptr<const be<s32>> mShieldIdx_s{};
    gptr<const be<f32>> mSearchShieldDist_s{};
    gptr<const be<s32>> mNoShieldEquipWpIdx_s{};
    gptr<const be<f32>> mNoShieldSearchDist_s{};
    gptr<const be<f32>> mUnReachableToRepathDist_s{};
    gptr<const be<f32>> mTooFarPathDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyNoiseTarget, mIsTrgChangeUnderWaterState_a, 0x20);
        BOTW_CHECK_OFFSET(EnemyNoiseTarget, mLostTime_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyNoiseTarget, mWeaponIdx_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyNoiseTarget, mRerouteTimeMin_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyNoiseTarget, mRerouteTimeMax_s, 0x30);
        BOTW_CHECK_OFFSET(EnemyNoiseTarget, mNearDist_s, 0x34);
        BOTW_CHECK_OFFSET(EnemyNoiseTarget, mFarDist_s, 0x38);
        BOTW_CHECK_OFFSET(EnemyNoiseTarget, mShieldIdx_s, 0x3c);
        BOTW_CHECK_OFFSET(EnemyNoiseTarget, mSearchShieldDist_s, 0x40);
        BOTW_CHECK_OFFSET(EnemyNoiseTarget, mNoShieldEquipWpIdx_s, 0x44);
        BOTW_CHECK_OFFSET(EnemyNoiseTarget, mNoShieldSearchDist_s, 0x48);
        BOTW_CHECK_OFFSET(EnemyNoiseTarget, mUnReachableToRepathDist_s, 0x4c);
        BOTW_CHECK_OFFSET(EnemyNoiseTarget, mTooFarPathDist_s, 0x50);
    }
};
BOTW_CHECK_SIZE(EnemyNoiseTarget, 0x54);

} // namespace uking::ai
