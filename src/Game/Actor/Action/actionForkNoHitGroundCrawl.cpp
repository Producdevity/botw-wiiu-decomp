// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNoHitGroundCrawl.h"

namespace uking::action {

void ForkNoHitGroundCrawl::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mEndRadius_s, "EndRadius");
}

BOTW_EXPORT(0x02215e3c, &ForkNoHitGroundCrawl::loadParams_);

} // namespace uking::action
