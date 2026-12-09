// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiItemRoot.h"

namespace uking::ai {

void ItemRoot::loadParams_() {
    getStaticParam(&mAtHitImpulseRate_s, "AtHitImpulseRate");
    getMapUnitParam(&mInitMotionStatus_m, "InitMotionStatus");
}

BOTW_EXPORT(0x026dc8d8, &ItemRoot::loadParams_);

} // namespace uking::ai
