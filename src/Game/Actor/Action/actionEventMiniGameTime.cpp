// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventMiniGameTime.h"

namespace uking::action {

void EventMiniGameTime::loadParams_() {
    getDynamicParam(&mCountMode_d, "CountMode");
    getDynamicParam(&mCountStartTime_d, "CountStartTime");
    getDynamicParam(&mMaxTime_d, "MaxTime");
    getDynamicParam(&mIsShowTimeUI_d, "IsShowTimeUI");
}

BOTW_EXPORT(0x021a8f48, &EventMiniGameTime::loadParams_);

} // namespace uking::action
