// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCalledEnemyMove.h"

namespace uking::ai {

void CalledEnemyMove::loadParams_() {
    getStaticParam(&mLostDist_s, "LostDist");
    getStaticParam(&mWaitDist_s, "WaitDist");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x02531fb4, &CalledEnemyMove::loadParams_);

} // namespace uking::ai
