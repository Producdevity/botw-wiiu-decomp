// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseRideEnemyBattle.h"

namespace uking::ai {

void HorseRideEnemyBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackRadius_s, "AttackRadius");
}

BOTW_EXPORT(0x026c4af4, &HorseRideEnemyBattle::loadParams_);

} // namespace uking::ai
