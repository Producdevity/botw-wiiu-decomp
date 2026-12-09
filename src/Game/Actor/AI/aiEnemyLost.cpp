// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyLost.h"

namespace uking::ai {

void EnemyLost::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mRailCheckInterval_s, "RailCheckInterval");
    getStaticParam(&mSealForceReturn_s, "SealForceReturn");
    getStaticParam(&mForceReturnNoCameraRad_s, "ForceReturnNoCameraRad");
}

BOTW_EXPORT(0x025baa68, &EnemyLost::loadParams_);

} // namespace uking::ai
