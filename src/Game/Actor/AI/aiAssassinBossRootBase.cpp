// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossRootBase.h"

namespace uking::ai {

void AssassinBossRootBase::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mChangeModeLifeRatio_s, "ChangeModeLifeRatio");
    getStaticParam(&mRockBallDamage_s, "RockBallDamage");
}

BOTW_EXPORT(0x024f6a10, &AssassinBossRootBase::loadParams_);

} // namespace uking::ai
