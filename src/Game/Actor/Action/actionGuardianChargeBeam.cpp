// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianChargeBeam.h"

namespace uking::action {

void GuardianChargeBeam::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
    getStaticParam(&mChargeRadius_s, "ChargeRadius");
    getStaticParam(&mColor_s, "Color");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0226e574, &GuardianChargeBeam::loadParams_);

} // namespace uking::action
