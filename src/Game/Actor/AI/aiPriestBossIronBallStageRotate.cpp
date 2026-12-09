// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossIronBallStageRotate.h"

namespace uking::ai {

void PriestBossIronBallStageRotate::loadParams_() {
    botw::abi::call<void>(0x0282665cu, this); // uking::ai::PriestBossIronBall::loadParams_
    getStaticParam(&mIronBallSummonRadius_s, "IronBallSummonRadius");
    getStaticParam(&mIronBallSummonArchAngle_s, "IronBallSummonArchAngle");
    getStaticParam(&mIronBallSummonOffsetY_s, "IronBallSummonOffsetY");
    getAITreeVariable(&mIsActive_a, "IsActive");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

BOTW_EXPORT(0x0282b02c, &PriestBossIronBallStageRotate::loadParams_);

} // namespace uking::ai
