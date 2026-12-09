// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTimelineAI.h"

namespace uking::ai {

void TimelineAI::loadParams_() {
    getStaticParam(&mIntervalToCheckSchedule_s, "IntervalToCheckSchedule");
}

BOTW_EXPORT(0x03277204, &TimelineAI::loadParams_);

} // namespace uking::ai
