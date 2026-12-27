// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossLswordFireBallRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

    bool isChangeable() const;

  protected:
    gptr<const be<f32>> mPredictPosRate_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mKeepDistance_s{};
    gptr<const be<f32>> mMoveSpeed_s{};
    gptr<const be<f32>> mYOffset_s{};
    gptr<const be<bool>> mIsThrowChildDevice_s{};
    gptr<const be<bool>> mIsNeedCreateChildDevice_s{};
    gptr<const sead::Vector3f> mBindPosOffset_s{};
    sead::SafeString mThrowActorName_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    be<u8> mFlag50{};
    BOTW_PAD(0x51, 0x03);
    be<s32> mMovePattern{};
    be<f32> mTimer58{};
    be<f32> mTimer5C{};
    BOTW_PAD(0x60, 0x30);
    sead::Vector3f mSavedTargetPos{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mPredictPosRate_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mPosReduceRatio_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mKeepDistance_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mMoveSpeed_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mYOffset_s, 0x30);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mIsThrowChildDevice_s, 0x34);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mIsNeedCreateChildDevice_s, 0x38);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mBindPosOffset_s, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mThrowActorName_d, 0x40);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mTargetPos_d, 0x48);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mTargetActor_d, 0x4c);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mFlag50, 0x50);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mMovePattern, 0x54);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mTimer58, 0x58);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mTimer5C, 0x5c);
        BOTW_CHECK_OFFSET(SiteBossLswordFireBallRoot, mSavedTargetPos, 0x90);
    }
};
BOTW_CHECK_SIZE(SiteBossLswordFireBallRoot, 0x9c);

} // namespace uking::ai
