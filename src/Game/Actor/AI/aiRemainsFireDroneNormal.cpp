// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainsFireDroneNormal.h"

namespace uking::ai {

void RemainsFireDroneNormal::loadParams_() {
    botw::abi::call<void>(0x025117bcu, this); // base::loadParams_
    getStaticParam(&mLightLengthOffset_s, "LightLengthOffset");
    getStaticParam(&mAdjustRadius_s, "AdjustRadius");
    getMapUnitParam(&mSearchLightType_m, "SearchLightType");
    getMapUnitParam(&mLightRadius_m, "LightRadius");
    getMapUnitParam(&mLightLength_m, "LightLength");
    getAITreeVariable(&mTargetSpeed_a, "TargetSpeed");
}

BOTW_EXPORT(0x02860d50, &RemainsFireDroneNormal::loadParams_);

} // namespace uking::ai
