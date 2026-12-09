// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/System/Action/actionSystemSetWindAction.h"

namespace uking::action {

void SystemSetWindAction::loadParams_() {
    getDynamicParam(&mWindDirX_d, "WindDirX");
    getDynamicParam(&mWindDirY_d, "WindDirY");
    getDynamicParam(&mWindDirZ_d, "WindDirZ");
    getDynamicParam(&mWindPower_d, "WindPower");
    getDynamicParam(&mIsAutoWind_d, "IsAutoWind");
}

BOTW_EXPORT(0x0338e9c8, &SystemSetWindAction::loadParams_);

} // namespace uking::action
