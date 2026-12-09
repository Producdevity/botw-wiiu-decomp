// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventControlRupeeUI.h"

namespace uking::action {

void EventControlRupeeUI::loadParams_() {
    getDynamicParam(&mTargetValue_d, "TargetValue");
    getDynamicParam(&mIsAppear_d, "IsAppear");
}

BOTW_EXPORT(0x0219fa40, &EventControlRupeeUI::loadParams_);

} // namespace uking::action
