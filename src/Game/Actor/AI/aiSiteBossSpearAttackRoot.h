// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossSpearAttackRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    void calc_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mThrowSpearRate_s{};
    gptr<const be<s32>> mBeamRate_s{};
    gptr<const be<s32>> mIceBulletRate_s{};
    gptr<const be<s32>> mSweepRateAtFar_s{};
    gptr<const be<s32>> mSweepRateAtNear_s{};
    gptr<const be<f32>> mReturnWaitCount_s{};
    gptr<const be<f32>> mBeamPatternChangeHP_s{};
    gptr<const be<f32>> mFarDistanceAttackRange_s{};
    gptr<const be<f32>> mNearDistanceAttackRange_s{};
    gptr<const be<f32>> mVerticalAttackRange_s{};
    gptr<const be<f32>> mOnIceBlockHeight_s{};
    gptr<const be<bool>> mIsBowAimedCounterOn_s{};
    gptr<const be<bool>> mIsIceBulletOn_s{};
    sead::SafeString mWarpAnchorFirstSuffix_s{};
    sead::SafeString mWarpAnchorAfterSuffix_s{};
    gptr<const sead::Vector3f> mChaseDist_s{};
    gptr<const sead::Vector3f> mChaseDistOffset_s{};
    gptr<be<bool>> mIsAttackPatternFixed_d{};
    BOTW_PAD(0x70, 0x03);
    u8 mFlag73{};
    BOTW_PAD(0x74, 0x04);
    be<s32> mCounter78{};
    BOTW_PAD(0x7c, 0x34);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mThrowSpearRate_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mBeamRate_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mIceBulletRate_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mSweepRateAtFar_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mSweepRateAtNear_s, 0x30);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mReturnWaitCount_s, 0x34);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mBeamPatternChangeHP_s, 0x38);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mFarDistanceAttackRange_s, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mNearDistanceAttackRange_s, 0x40);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mVerticalAttackRange_s, 0x44);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mOnIceBlockHeight_s, 0x48);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mIsBowAimedCounterOn_s, 0x4c);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mIsIceBulletOn_s, 0x50);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mWarpAnchorFirstSuffix_s, 0x54);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mWarpAnchorAfterSuffix_s, 0x5c);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mChaseDist_s, 0x64);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mChaseDistOffset_s, 0x68);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mIsAttackPatternFixed_d, 0x6c);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mFlag73, 0x73);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackRoot, mCounter78, 0x78);
    }
};
BOTW_CHECK_SIZE(SiteBossSpearAttackRoot, 0xb0);

} // namespace uking::ai
