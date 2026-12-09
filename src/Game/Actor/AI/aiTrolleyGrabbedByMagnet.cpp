// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTrolleyGrabbedByMagnet.h"

namespace uking::ai {

void TrolleyGrabbedByMagnet::loadParams_() {
    getDynamicParam(&mRailDist_d, "RailDist");
    getDynamicParam(&mRailPos_d, "RailPos");
    getDynamicParam(&mRailDir_d, "RailDir");
}

BOTW_EXPORT(0x0293fecc, &TrolleyGrabbedByMagnet::loadParams_);

} // namespace uking::ai
