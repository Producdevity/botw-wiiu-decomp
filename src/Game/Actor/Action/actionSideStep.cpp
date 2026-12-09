// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSideStep.h"

namespace uking::action {

void SideStep::loadParams_() {
    getStaticParam(&mRotSpeedRatio_s, "RotSpeedRatio");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x023b76ac, &SideStep::loadParams_);

} // namespace uking::action
