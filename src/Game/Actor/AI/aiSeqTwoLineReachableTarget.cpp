// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSeqTwoLineReachableTarget.h"

namespace uking::ai {

void SeqTwoLineReachableTarget::loadParams_() {
    getStaticParam(&mReachableCheckType1_s, "ReachableCheckType1");
    getStaticParam(&mReachableCheckType2_s, "ReachableCheckType2");
}

BOTW_EXPORT(0x02898f4c, &SeqTwoLineReachableTarget::loadParams_);

} // namespace uking::ai
