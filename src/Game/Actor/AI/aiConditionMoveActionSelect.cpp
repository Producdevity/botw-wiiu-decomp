// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiConditionMoveActionSelect.h"

namespace uking::ai {

void ConditionMoveActionSelect::loadParams_() {
    getStaticParam(&mCheckLineReachable_s, "CheckLineReachable");
    getDynamicParam(&mDistanceKept_d, "DistanceKept");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x025523d0, &ConditionMoveActionSelect::loadParams_);

} // namespace uking::ai
