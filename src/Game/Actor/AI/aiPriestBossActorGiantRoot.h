// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

struct ActionChoicePool;

class PriestBossActorGiantRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mFreqIronBallAttack_s{};
    gptr<const be<f32>> mFreqBigEarthReleaseAttack_s{};
    gptr<const be<f32>> mFreqEyeBeamAttack_s{};
    gptr<const be<f32>> mFreqStageRotation_s{};
    gptr<const be<f32>> mFloatDistFromPlayer_s{};
    gptr<const be<bool>> mIsFreeMoving_s{};
    gptr<be<f32>> mKeepDistFromGround_a{};
    gptr<be<bool>> mIsActive_a{};
    gptr<be<bool>> mIsArrivedAtDestination_a{};
    gptr<sead::Vector3f> mDestinationPos_a{};
    gptr<sead::Vector3f> mFacePos_a{};
    be<u32> mPad50{};
    be<s32> mState{};
    be<s32> mNextState{};
    gptr<ActionChoicePool> mActionChoices{};
    be<u32> mActionCounts[11]{};
    be<f32> mTimerA{};
    be<f32> mTimerB{};
    be<f32> mTimerC{};
    gptr<const char> mField98{};
    be<f32> mField9c{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mFreqIronBallAttack_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mFreqBigEarthReleaseAttack_s, 0x28);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mFreqEyeBeamAttack_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mFreqStageRotation_s, 0x30);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mFloatDistFromPlayer_s, 0x34);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mIsFreeMoving_s, 0x38);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mKeepDistFromGround_a, 0x3c);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mIsActive_a, 0x40);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mIsArrivedAtDestination_a, 0x44);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mDestinationPos_a, 0x48);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mFacePos_a, 0x4c);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mState, 0x54);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mNextState, 0x58);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mActionChoices, 0x5c);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mActionCounts, 0x60);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mTimerA, 0x8c);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mTimerB, 0x90);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mTimerC, 0x94);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mField98, 0x98);
        BOTW_CHECK_OFFSET(PriestBossActorGiantRoot, mField9c, 0x9c);
    }
};
BOTW_CHECK_SIZE(PriestBossActorGiantRoot, 0xa0);

} // namespace uking::ai
