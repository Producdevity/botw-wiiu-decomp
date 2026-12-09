// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTargetPosTracking.h"

namespace uking::ai {

void TargetPosTracking::loadParams_() {
    getStaticParam(&mTrackSpeed_s, "TrackSpeed");
    getStaticParam(&mIsStoppedByJustAvoid_s, "IsStoppedByJustAvoid");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0292f5c0, &TargetPosTracking::loadParams_);

} // namespace uking::ai
