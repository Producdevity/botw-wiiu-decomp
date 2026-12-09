// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWeaponEquipEnemyWakeUp.h"

namespace uking::ai {

void WeaponEquipEnemyWakeUp::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mShieldIdx_s, "ShieldIdx");
    getStaticParam(&mWeaponGetRange_s, "WeaponGetRange");
}

BOTW_EXPORT(0x029702c4, &WeaponEquipEnemyWakeUp::loadParams_);

} // namespace uking::ai
