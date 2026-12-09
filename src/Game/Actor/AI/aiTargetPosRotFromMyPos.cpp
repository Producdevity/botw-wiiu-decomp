// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTargetPosRotFromMyPos.h"

namespace uking::ai {

void TargetPosRotFromMyPos::loadParams_() {
    botw::abi::call<void>(0x02919b40u, this); // base::loadParams_
    getStaticParam(&mIsRandSign_s, "IsRandSign");
    getStaticParam(&mAngle_s, "Angle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mMinDist_s, "MinDist");
}

BOTW_EXPORT(0x0292e98c, &TargetPosRotFromMyPos::loadParams_);

} // namespace uking::ai
