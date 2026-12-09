// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayUiStaffRollImage.h"

namespace uking::action {

void EventPlayUiStaffRollImage::loadParams_() {
    getDynamicParam(&mClipIndex_d, "ClipIndex");
    getDynamicParam(&mStartIdx_d, "StartIdx");
    getDynamicParam(&mEndIdx_d, "EndIdx");
}

BOTW_EXPORT(0x021b60f8, &EventPlayUiStaffRollImage::loadParams_);

} // namespace uking::action
