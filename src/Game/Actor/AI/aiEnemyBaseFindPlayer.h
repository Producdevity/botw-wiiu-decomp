// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyBaseFindPlayer : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mSurpriseAttackPer_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mLostTimer_s{};
    gptr<const be<s32>> mSurpriseAttackTime_s{};
    gptr<const be<s32>> mSurpriseAttackTimeRand_s{};
    gptr<const be<s32>> mRerouteTimeMin_s{};
    gptr<const be<s32>> mRerouteTimeMax_s{};
    gptr<const be<s32>> mRestreintTime_s{};
    gptr<const be<s32>> mRetTiredFromTime_s{};
    gptr<const be<f32>> mSurpriseAttackRange_s{};
    gptr<const be<f32>> mAttackRange_s{};
    gptr<const be<f32>> mAttackVMin_s{};
    gptr<const be<f32>> mAttackVMax_s{};
    gptr<const be<f32>> mSwiftAttackVMin_s{};
    gptr<const be<f32>> mSwiftAttackVMax_s{};
    gptr<const be<f32>> mRestreintTiredDist_s{};
    gptr<const be<f32>> mForceFirstAttackDist_s{};
    gptr<const be<f32>> mRetForceFirstAttackDist_s{};
    gptr<const be<f32>> mPathTooLongDist_s{};
    gptr<const be<f32>> mNoSearchFromTiredDist_s{};
    gptr<be<bool>> mIsTryingReturnRestreint_a{};
    be<f32> mTimer74{};
    be<f32> mTimer78{};
    be<u32> mStateFlags{};
    BOTW_PAD(0x80, 0x8);
    be<s32> mTiredTimer{};
    be<s32> mTiredTimerMax{};
    BOTW_PAD(0x90, 0x10);
    be<f32> mTimerA0{};
    be<s32> mRetTiredTimer{};
    be<s32> mRetTiredTimerMax{};
    be<f32> mLastDist{};
    sead::Vector3f mLastPos{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mSurpriseAttackPer_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mWeaponIdx_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mLostTimer_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mSurpriseAttackTime_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mSurpriseAttackTimeRand_s, 0x30);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mRerouteTimeMin_s, 0x34);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mRerouteTimeMax_s, 0x38);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mRestreintTime_s, 0x3c);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mRetTiredFromTime_s, 0x40);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mSurpriseAttackRange_s, 0x44);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mAttackRange_s, 0x48);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mAttackVMin_s, 0x4c);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mAttackVMax_s, 0x50);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mSwiftAttackVMin_s, 0x54);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mSwiftAttackVMax_s, 0x58);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mRestreintTiredDist_s, 0x5c);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mForceFirstAttackDist_s, 0x60);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mRetForceFirstAttackDist_s, 0x64);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mPathTooLongDist_s, 0x68);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mNoSearchFromTiredDist_s, 0x6c);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mIsTryingReturnRestreint_a, 0x70);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mTimer74, 0x74);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mTimer78, 0x78);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mStateFlags, 0x7c);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mTiredTimer, 0x88);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mTiredTimerMax, 0x8c);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mTimerA0, 0xa0);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mRetTiredTimer, 0xa4);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mRetTiredTimerMax, 0xa8);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mLastDist, 0xac);
        BOTW_CHECK_OFFSET(EnemyBaseFindPlayer, mLastPos, 0xb0);
    }
};
BOTW_CHECK_SIZE(EnemyBaseFindPlayer, 0xbc);

} // namespace uking::ai
