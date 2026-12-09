// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyBattleWithAreaCheck.h"

namespace uking::ai {

void EnemyBattleWithAreaCheck::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackVMin_s, "AttackVMin");
    getStaticParam(&mAttackVMax_s, "AttackVMax");
    getStaticParam(&mAttackFar_s, "AttackFar");
}

BOTW_EXPORT(0x02598298, &EnemyBattleWithAreaCheck::loadParams_);

} // namespace uking::ai
