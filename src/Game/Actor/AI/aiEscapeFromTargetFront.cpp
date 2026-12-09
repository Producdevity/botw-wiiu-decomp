// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEscapeFromTargetFront.h"

namespace uking::ai {

void EscapeFromTargetFront::loadParams_() {
    getStaticParam(&mMaxTime_s, "MaxTime");
    getStaticParam(&mMinTime_s, "MinTime");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mUseCameraFrontByTargetPlayer_s, "UseCameraFrontByTargetPlayer");
}

BOTW_EXPORT(0x02607194, &EscapeFromTargetFront::loadParams_);

} // namespace uking::ai
