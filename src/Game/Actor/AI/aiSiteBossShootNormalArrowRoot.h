// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossShootNormalArrowRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isChangeable() const;

  protected:
    gptr<const be<s32>> mArrowNum_s{};
    gptr<const be<s32>> mAtMinDamage_s{};
    gptr<const be<s32>> mAttackPower_s{};
    gptr<const be<s32>> mAddAttackPower_s{};
    gptr<const be<s32>> mAvoidCountMax_s{};
    gptr<const be<s32>> mSeqAvoidRate_s{};
    gptr<const be<s32>> mUpDownAvoidRate_s{};
    gptr<const be<f32>> mHoldTime_s{};
    gptr<const be<f32>> mInitHoldTime_s{};
    gptr<const be<f32>> mAvoidLifeRate_s{};
    gptr<const be<f32>> mAvoidAngle_s{};
    gptr<const be<f32>> mAvoidDist_s{};
    gptr<const be<f32>> mAvoidDistRand_s{};
    gptr<const be<f32>> mAvoidWaitCount_s{};
    gptr<const be<f32>> mAvoidWaitCountRand_s{};
    gptr<const be<f32>> mKeepDistance_s{};
    gptr<const be<f32>> mTrigEventAtHold_s{};
    gptr<const be<f32>> mSpineControlOffsetAngleLR_s{};
    gptr<const be<f32>> mSpineControlOffsetAngleUD_s{};
    gptr<const be<bool>> mIsFinishAtNoDevice_s{};
    gptr<const be<bool>> mIsIgnoreCancelAttack_s{};
    gptr<const be<bool>> mIsKeepDistance_s{};
    sead::SafeString mArrowName_s{};
    gptr<const sead::Vector3f> mChaseDist_s{};
    gptr<const sead::Vector3f> mChaseDistOffset_s{};
    gptr<const sead::Vector3f> mReflectOffset_s{};
    gptr<be<bool>> mIsCancelAttack_d{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mArrowNum_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mAtMinDamage_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mAttackPower_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mAddAttackPower_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mAvoidCountMax_s, 0x30);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mSeqAvoidRate_s, 0x34);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mUpDownAvoidRate_s, 0x38);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mHoldTime_s, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mInitHoldTime_s, 0x40);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mAvoidLifeRate_s, 0x44);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mAvoidAngle_s, 0x48);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mAvoidDist_s, 0x4c);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mAvoidDistRand_s, 0x50);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mAvoidWaitCount_s, 0x54);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mAvoidWaitCountRand_s, 0x58);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mKeepDistance_s, 0x5c);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mTrigEventAtHold_s, 0x60);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mSpineControlOffsetAngleLR_s, 0x64);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mSpineControlOffsetAngleUD_s, 0x68);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mIsFinishAtNoDevice_s, 0x6c);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mIsIgnoreCancelAttack_s, 0x70);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mIsKeepDistance_s, 0x74);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mArrowName_s, 0x78);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mChaseDist_s, 0x80);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mChaseDistOffset_s, 0x84);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mReflectOffset_s, 0x88);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mIsCancelAttack_d, 0x8c);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrowRoot, mTargetPos_d, 0x90);
    }
};
BOTW_CHECK_SIZE(SiteBossShootNormalArrowRoot, 0x94);

} // namespace uking::ai
