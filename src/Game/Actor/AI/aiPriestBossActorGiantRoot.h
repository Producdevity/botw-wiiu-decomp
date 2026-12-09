// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossActorGiantRoot : public ksys::act::ai::Ai {
  public:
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
    }
};
BOTW_CHECK_SIZE(PriestBossActorGiantRoot, 0x50);

} // namespace uking::ai
