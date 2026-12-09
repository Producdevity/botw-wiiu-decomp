// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyFeintBattle.h"

namespace uking::ai {

void EnemyFeintBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mIsAttackEnd_s, "IsAttackEnd");
}

BOTW_EXPORT(0x025a8b90, &EnemyFeintBattle::loadParams_);

} // namespace uking::ai
