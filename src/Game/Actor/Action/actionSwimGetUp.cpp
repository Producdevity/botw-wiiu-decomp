// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimGetUp.h"

namespace uking::action {

void SwimGetUp::loadParams_() {
    botw::abi::call<void>(0x02254514u, this); // base::loadParams_
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatRadius_s, "FloatRadius");
    getStaticParam(&mFloatCycleTime_s, "FloatCycleTime");
    getStaticParam(&mChangeDepthSpeed_s, "ChangeDepthSpeed");
    getStaticParam(&mUnderWaterDepth_s, "UnderWaterDepth");
}

BOTW_EXPORT(0x0240f678, &SwimGetUp::loadParams_);

} // namespace uking::action
