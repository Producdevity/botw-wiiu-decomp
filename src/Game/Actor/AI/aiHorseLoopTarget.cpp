// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseLoopTarget.h"

namespace uking::ai {

void HorseLoopTarget::loadParams_() {
    getStaticParam(&mTargetName_s, "TargetName");
    getStaticParam(&mIsFlip_s, "IsFlip");
}

BOTW_EXPORT(0x03894df4, &HorseLoopTarget::loadParams_);

} // namespace uking::ai
