// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemySomeIgniteBattle.h"

namespace uking::ai {

void EnemySomeIgniteBattle::loadParams_() {
    botw::abi::call<void>(0x0252e858u, this); // uking::ai::BreathAttackEnemyBattle::loadParams_
    getStaticParam(&mIgniteNum_s, "IgniteNum");
}

BOTW_EXPORT(0x025f5b7c, &EnemySomeIgniteBattle::loadParams_);

} // namespace uking::ai
