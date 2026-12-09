// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossActorGiantRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossActorGiantRoot::loadParams_() {
    botw::abi::call<void>(0x0280c430u, this); // base::loadParams_
    getStaticParam(&mFreqIronBallAttack_s, "FreqIronBallAttack");
    getStaticParam(&mFreqBigEarthReleaseAttack_s, "FreqBigEarthReleaseAttack");
    getStaticParam(&mFreqEyeBeamAttack_s, "FreqEyeBeamAttack");
    getStaticParam(&mFreqStageRotation_s, "FreqStageRotation");
    getStaticParam(&mFloatDistFromPlayer_s, "FloatDistFromPlayer");
    getStaticParam(&mIsFreeMoving_s, "IsFreeMoving");
    getAITreeVariable(&mKeepDistFromGround_a, "KeepDistFromGround");
    getAITreeVariable(&mIsActive_a, "IsActive");
    getAITreeVariable(&mIsArrivedAtDestination_a, "IsArrivedAtDestination");
    getAITreeVariable(&mDestinationPos_a, "DestinationPos");
    getAITreeVariable(&mFacePos_a, "FacePos");
}

BOTW_EXPORT(0x02804a60, &PriestBossActorGiantRoot::loadParams_);

BOTW_EXPORT(0x0280195c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0280c3ccu>);
BOTW_EXPORT(0x0280541c, &aiHandlePendingChildChange);

} // namespace uking::ai
