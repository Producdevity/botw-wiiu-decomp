// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLandHumGourmandEnemyNormal.h"

namespace uking::ai {

void LandHumGourmandEnemyNormal::loadParams_() {
    botw::abi::call<void>(0x026fb114u, this); // uking::ai::LandHumEnemyNormal::loadParams_
    getStaticParam(&mRefindBaitTime_s, "RefindBaitTime");
    getStaticParam(&mEatArea_s, "EatArea");
    getStaticParam(&mEatNavType_s, "EatNavType");
    getAITreeVariable(&mTargetBaitActorLink_a, "TargetBaitActorLink");
    getAITreeVariable(&mIsTrgChangeUnderWaterState_a, "IsTrgChangeUnderWaterState");
}

BOTW_EXPORT(0x027120c8, &LandHumGourmandEnemyNormal::loadParams_);

} // namespace uking::ai
