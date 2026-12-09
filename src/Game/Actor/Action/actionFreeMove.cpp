// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreeMove.h"

namespace uking::action {

void FreeMove::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mSpeedAddRate_s, "SpeedAddRate");
    getStaticParam(&mAngleSpeed_s, "AngleSpeed");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mAllowPitchRotation_s, "AllowPitchRotation");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

BOTW_EXPORT(0x0222aadc, &FreeMove::loadParams_);

} // namespace uking::action
