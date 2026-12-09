// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStoneShootEnemyBattle.h"

namespace uking::ai {

void StoneShootEnemyBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mShootItemName_s, "ShootItemName");
}

BOTW_EXPORT(0x02902538, &StoneShootEnemyBattle::loadParams_);

} // namespace uking::ai
