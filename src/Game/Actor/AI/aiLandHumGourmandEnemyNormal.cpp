// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLandHumGourmandEnemyNormal.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void LandHumGourmandEnemyNormal::loadParams_() {
    botw::abi::call<void>(0x026fb114u, this); // uking::ai::LandHumEnemyNormal::loadParams_
    getStaticParam(&mRefindBaitTime_s, "RefindBaitTime");
    getStaticParam(&mEatArea_s, "EatArea");
    getStaticParam(&mEatNavType_s, "EatNavType");
    getAITreeVariable(&mTargetBaitActorLink_a, "TargetBaitActorLink");
    getAITreeVariable(&mIsTrgChangeUnderWaterState_a, "IsTrgChangeUnderWaterState");
}

void LandHumGourmandEnemyNormal::leave_() { botw::abi::call<void>(0x026fb110u, this); }

BOTW_EXPORT(0x027120c8, &LandHumGourmandEnemyNormal::loadParams_);

BOTW_EXPORT(0x027120c4, &LandHumGourmandEnemyNormal::leave_);
BOTW_EXPORT(0x02713da8, &aiHandlePendingChildChange);

} // namespace uking::ai
