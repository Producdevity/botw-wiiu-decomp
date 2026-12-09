// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTargetInFanAreaSelect.h"

namespace uking::ai {

void TargetInFanAreaSelect::loadParams_() {
    botw::abi::call<void>(0x02922440u, this); // base::loadParams_
    getStaticParam(&mNearYMax_s, "NearYMax");
    getStaticParam(&mNearYMin_s, "NearYMin");
    getStaticParam(&mFarYMax_s, "FarYMax");
    getStaticParam(&mFarYMin_s, "FarYMin");
    getStaticParam(&mXZRange_s, "XZRange");
    getStaticParam(&mAngle_s, "Angle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02922820, &TargetInFanAreaSelect::loadParams_);

} // namespace uking::ai
