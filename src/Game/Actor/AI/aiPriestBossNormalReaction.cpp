// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossNormalReaction.h"

namespace uking::ai {

void PriestBossNormalReaction::loadParams_() {
    botw::abi::call<void>(0x025a1c34u, this); // uking::ai::EnemyDefaultReaction::loadParams_
    getStaticParam(&mIsUseQuickRecover_s, "IsUseQuickRecover");
    getAITreeVariable(&mPriestBossUrbosasFuryEShock_a, "PriestBossUrbosasFuryEShock");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

BOTW_EXPORT(0x02833aec, &PriestBossNormalReaction::loadParams_);

} // namespace uking::ai
