// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossGiantEnemyRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossGiantEnemyRoot::loadParams_() {
    botw::abi::call<void>(0x0280068cu, this); // uking::ai::PriestBossActorEnemyRoot::loadParams_
    getStaticParam(&mInvalidateIronBallDamageFrame_s, "InvalidateIronBallDamageFrame");
    getAITreeVariable(&mPriestBossDownSideASPlaying_a, "PriestBossDownSideASPlaying");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

BOTW_EXPORT(0x0281f488, &PriestBossGiantEnemyRoot::loadParams_);

BOTW_EXPORT(0x02820890, &aiHandlePendingChildChange);

} // namespace uking::ai
