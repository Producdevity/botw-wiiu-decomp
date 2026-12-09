// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLandHumEnemyNormal.h"

namespace uking::ai {

void LandHumEnemyNormal::loadParams_() {
    botw::abi::call<void>(0x025c6c6cu, this); // uking::ai::EnemyNormal::loadParams_
    getStaticParam(&mTerrorIgnoreDist_s, "TerrorIgnoreDist");
    getStaticParam(&mExplosivesSearchDist_s, "ExplosivesSearchDist");
    getStaticParam(&mExplosivesSearchSpeed_s, "ExplosivesSearchSpeed");
    getStaticParam(&mExplosivesSearchAng_s, "ExplosivesSearchAng");
}

BOTW_EXPORT(0x026fb114, &LandHumEnemyNormal::loadParams_);

} // namespace uking::ai
