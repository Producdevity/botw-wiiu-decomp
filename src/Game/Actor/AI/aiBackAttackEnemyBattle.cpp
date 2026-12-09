// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBackAttackEnemyBattle.h"

namespace uking::ai {

void BackAttackEnemyBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mBackAttackAngle_s, "BackAttackAngle");
}

BOTW_EXPORT(0x02508c4c, &BackAttackEnemyBattle::loadParams_);

} // namespace uking::ai
