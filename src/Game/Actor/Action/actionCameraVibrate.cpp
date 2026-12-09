// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCameraVibrate.h"

namespace uking::action {

void CameraVibrate::loadParams_() {
    getMapUnitParam(&mCameraPattern_m, "CameraPattern");
    getMapUnitParam(&mCameraPower_m, "CameraPower");
    getMapUnitParam(&mCameraRange_m, "CameraRange");
    getStaticParam(&mIsSound_s, "IsSound");
    getStaticParam(&mStartSoundName_s, "StartSoundName");
    getStaticParam(&mLoopSoundName_s, "LoopSoundName");
}

BOTW_EXPORT(0x0206d0e0, &CameraVibrate::loadParams_);

} // namespace uking::action
