// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossFirstBattle.h"

namespace uking::ai {

void AssassinBossFirstBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mIronBallKeyName_s, "IronBallKeyName");
    getStaticParam(&mGuardAngle_s, "GuardAngle");
    getStaticParam(&mAttackInterseptDist_s, "AttackInterseptDist");
}

BOTW_EXPORT(0x024ee420, &AssassinBossFirstBattle::loadParams_);

} // namespace uking::ai
