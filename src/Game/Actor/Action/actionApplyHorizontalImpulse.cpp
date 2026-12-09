// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionApplyHorizontalImpulse.h"

namespace uking::action {

void ApplyHorizontalImpulse::loadParams_() {
    getDynamicParam(&mDynVel_d, "DynVel");
    getDynamicParam(&mDynAngVel_d, "DynAngVel");
    getMapUnitParam(&mIsBreakable_m, "IsBreakable");
    getMapUnitParam(&mEnableToEmitSpEffect_m, "EnableToEmitSpEffect");
}

BOTW_EXPORT(0x020dade8, &ApplyHorizontalImpulse::loadParams_);

} // namespace uking::action
