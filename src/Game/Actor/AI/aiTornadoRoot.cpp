// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTornadoRoot.h"

namespace uking::ai {

void TornadoRoot::loadParams_() {
    getStaticParam(&mIsHitOnlyPlayer_s, "IsHitOnlyPlayer");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
}

BOTW_EXPORT(0x02937e8c, &TornadoRoot::loadParams_);

} // namespace uking::ai
