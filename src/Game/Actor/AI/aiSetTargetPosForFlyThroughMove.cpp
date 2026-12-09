// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSetTargetPosForFlyThroughMove.h"

namespace uking::ai {

void SetTargetPosForFlyThroughMove::loadParams_() {
    getStaticParam(&mTargetPosFixDist_s, "TargetPosFixDist");
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0289bd40, &SetTargetPosForFlyThroughMove::loadParams_);

} // namespace uking::ai
