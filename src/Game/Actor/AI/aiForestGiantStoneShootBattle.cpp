// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiForestGiantStoneShootBattle.h"

namespace uking::ai {

void ForestGiantStoneShootBattle::loadParams_() {
    botw::abi::call<void>(0x02902538u, this); // uking::ai::StoneShootEnemyBattle::loadParams_
    getStaticParam(&mShootItemRate1_s, "ShootItemRate1");
    getStaticParam(&mForceAttackArea_s, "ForceAttackArea");
    getStaticParam(&mShootItemName2_s, "ShootItemName2");
}

BOTW_EXPORT(0x02627d80, &ForestGiantStoneShootBattle::loadParams_);

} // namespace uking::ai
