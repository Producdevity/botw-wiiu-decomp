// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossGiantStageRotRoot : public ksys::act::ai::Ai {
  public:
    static PriestBossGiantStageRotRoot* construct(PriestBossGiantStageRotRoot* self,
                                                  const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mCentralAngle_s{};
    gptr<const be<f32>> mPercentRadiusHeight_s{};
    gptr<const be<f32>> mIronBallHeightOffset_s{};
    gptr<const be<f32>> mArcPercent_s{};
    gptr<const be<f32>> mZOffset_s{};
    gptr<const be<f32>> mZOffsetIndex_s{};
    gptr<const be<f32>> mHoldBallsCounterLength_s{};
    gptr<const be<f32>> mBallsReleaseIntervalFrames_s{};
    gptr<be<f32>> mKeepDistFromGround_a{};
    gptr<be<bool>> mIsActive_a{};
    gptr<sead::Vector3f> mFacePos_a{};
    gptr<sead::Vector3f> mDestinationPos_a{};
    gptr<void> mPriestBossMetaAIUnit_a{};
    BOTW_PAD(0x58, 0x30c);
    be<s32> mStageRotPhase{};
    be<bool> mReverseDir{};
    BOTW_PAD(0x369, 0x3);
    be<s32> mStageRotTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mCentralAngle_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mPercentRadiusHeight_s, 0x28);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mIronBallHeightOffset_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mArcPercent_s, 0x30);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mZOffset_s, 0x34);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mZOffsetIndex_s, 0x38);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mHoldBallsCounterLength_s, 0x3c);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mBallsReleaseIntervalFrames_s, 0x40);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mKeepDistFromGround_a, 0x44);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mIsActive_a, 0x48);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mFacePos_a, 0x4c);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mDestinationPos_a, 0x50);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mPriestBossMetaAIUnit_a, 0x54);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mStageRotPhase, 0x364);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mReverseDir, 0x368);
        BOTW_CHECK_OFFSET(PriestBossGiantStageRotRoot, mStageRotTimer, 0x36c);
    }
};
BOTW_CHECK_SIZE(PriestBossGiantStageRotRoot, 0x370);

} // namespace uking::ai
