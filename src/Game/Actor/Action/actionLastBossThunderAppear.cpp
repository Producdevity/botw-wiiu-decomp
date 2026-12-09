// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossThunderAppear.h"

namespace uking::action {

void LastBossThunderAppear::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAppearTime_s, "AppearTime");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
}

BOTW_EXPORT(0x022e0658, &LastBossThunderAppear::loadParams_);

} // namespace uking::action
