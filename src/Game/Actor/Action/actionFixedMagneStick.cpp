// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFixedMagneStick.h"

namespace uking::action {

void FixedMagneStick::loadParams_() {
    getMapUnitParam(&mGrabbedMagneReleaseTime_m, "GrabbedMagneReleaseTime");
    getAITreeVariable(&mMagneStickLength_a, "MagneStickLength");
    getAITreeVariable(&mIsTargetFixedAcceptor_a, "IsTargetFixedAcceptor");
}

BOTW_EXPORT(0x021d26d4, &FixedMagneStick::loadParams_);

} // namespace uking::action
