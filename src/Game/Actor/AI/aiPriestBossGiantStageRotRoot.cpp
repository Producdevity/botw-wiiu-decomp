// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossGiantStageRotRoot.h"

namespace uking::ai {

void PriestBossGiantStageRotRoot::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this); // base::loadParams_
    getStaticParam(&mCentralAngle_s, "CentralAngle");
    getStaticParam(&mPercentRadiusHeight_s, "PercentRadiusHeight");
    getStaticParam(&mIronBallHeightOffset_s, "IronBallHeightOffset");
    getStaticParam(&mArcPercent_s, "ArcPercent");
    getStaticParam(&mZOffset_s, "ZOffset");
    getStaticParam(&mZOffsetIndex_s, "ZOffsetIndex");
    getStaticParam(&mHoldBallsCounterLength_s, "HoldBallsCounterLength");
    getStaticParam(&mBallsReleaseIntervalFrames_s, "BallsReleaseIntervalFrames");
    getAITreeVariable(&mKeepDistFromGround_a, "KeepDistFromGround");
    getAITreeVariable(&mIsActive_a, "IsActive");
    getAITreeVariable(&mFacePos_a, "FacePos");
    getAITreeVariable(&mDestinationPos_a, "DestinationPos");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

BOTW_EXPORT(0x028238fc, &PriestBossGiantStageRotRoot::loadParams_);

} // namespace uking::ai
