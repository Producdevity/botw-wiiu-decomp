// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiViewWaitEndWhenAimed.h"

namespace uking::ai {

void ViewWaitEndWhenAimed::loadParams_() {
    botw::abi::call<void>(0x02935b38u, this); // base::loadParams_
    getStaticParam(&mEndTime_s, "EndTime");
    getStaticParam(&mAimedAngle_s, "AimedAngle");
    getStaticParam(&mBowRange_s, "BowRange");
    getStaticParam(&mBoneName_s, "BoneName");
}

BOTW_EXPORT(0x02960ba0, &ViewWaitEndWhenAimed::loadParams_);

} // namespace uking::ai
