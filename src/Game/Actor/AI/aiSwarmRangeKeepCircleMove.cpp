// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSwarmRangeKeepCircleMove.h"

namespace uking::ai {

void SwarmRangeKeepCircleMove::loadParams_() {
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mUpdateCircleMoveDistance_s, "UpdateCircleMoveDistance");
}

BOTW_EXPORT(0x0290cfd8, &SwarmRangeKeepCircleMove::loadParams_);

} // namespace uking::ai
