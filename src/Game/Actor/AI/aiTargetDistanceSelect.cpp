// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTargetDistanceSelect.h"

namespace uking::ai {

void TargetDistanceSelect::loadParams_() {
    getStaticParam(&mBoundaryDistance_s, "BoundaryDistance");
    getStaticParam(&mOverlapDistance_s, "OverlapDistance");
    getStaticParam(&mIsUpdateTarget_s, "IsUpdateTarget");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0291f758, &TargetDistanceSelect::loadParams_);

} // namespace uking::ai
