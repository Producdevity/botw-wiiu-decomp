// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWaitForTargetClose.h"

namespace uking::ai {

void WaitForTargetClose::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRange_s, "Range");
    getStaticParam(&mFailRange_s, "FailRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02965930, &WaitForTargetClose::loadParams_);

} // namespace uking::ai
