// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/AI/aiHorseEscapeRouteRailAI.h"

namespace uking::ai {

void HorseEscapeRouteRailAI::loadParams_() {
    getStaticParam(&mCount_s, "Count");
    getStaticParam(&mUpdatePosDistance_s, "UpdatePosDistance");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x032d6e48, &HorseEscapeRouteRailAI::loadParams_);

} // namespace uking::ai
