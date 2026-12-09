// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossLswordFireBallRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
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
    }
};
BOTW_CHECK_SIZE(SiteBossLswordFireBallRoot, 0x50);

} // namespace uking::ai
