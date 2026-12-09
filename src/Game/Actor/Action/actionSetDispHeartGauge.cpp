// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetDispHeartGauge.h"

namespace uking::action {

void SetDispHeartGauge::loadParams_() {
    getDynamicParam(&mIsDisplay_d, "IsDisplay");
    getDynamicParam(&mIsDisplayEx_d, "IsDisplayEx");
    getDynamicParam(&mIsGetDemo_d, "IsGetDemo");
}

BOTW_EXPORT(0x023a132c, &SetDispHeartGauge::loadParams_);

} // namespace uking::action
