// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTrolleyOnRail.h"

namespace uking::ai {

void TrolleyOnRail::loadParams_() {
    getDynamicParam(&mRailDist_d, "RailDist");
    getDynamicParam(&mVelocityReduce_d, "VelocityReduce");
    getDynamicParam(&mRailPos_d, "RailPos");
    getDynamicParam(&mRailDir_d, "RailDir");
}

BOTW_EXPORT(0x02941230, &TrolleyOnRail::loadParams_);

} // namespace uking::ai
