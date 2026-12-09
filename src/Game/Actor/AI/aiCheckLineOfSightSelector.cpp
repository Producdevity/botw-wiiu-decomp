// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCheckLineOfSightSelector.h"

namespace uking::ai {

void CheckLineOfSightSelector::loadParams_() {
    getStaticParam(&mDirectionNum_s, "DirectionNum");
    getStaticParam(&mDirectionAngle_s, "DirectionAngle");
    getStaticParam(&mDistance_s, "Distance");
    getStaticParam(&mRadiusScale_s, "RadiusScale");
}

BOTW_EXPORT(0x0253b714, &CheckLineOfSightSelector::loadParams_);

} // namespace uking::ai
