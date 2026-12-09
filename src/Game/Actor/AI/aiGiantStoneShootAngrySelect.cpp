// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGiantStoneShootAngrySelect.h"

namespace uking::ai {

void GiantStoneShootAngrySelect::loadParams_() {
    getStaticParam(&mThrowableAngryRate_s, "ThrowableAngryRate");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mIgniteHandle_d, "IgniteHandle");
}

BOTW_EXPORT(0x026589ec, &GiantStoneShootAngrySelect::loadParams_);

} // namespace uking::ai
