// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Camera/Action/actionCameraEventFocusDistSetting.h"

namespace uking::action {

void CameraEventFocusDistSetting::loadParams_() {
    getDynamicParam(&mClipIndex_d, "ClipIndex");
    getDynamicParam(&mFocusDistStart_d, "FocusDistStart");
    getDynamicParam(&mFocusDistEnd_d, "FocusDistEnd");
}

BOTW_EXPORT(0x02ba914c, &CameraEventFocusDistSetting::loadParams_);

} // namespace uking::action
