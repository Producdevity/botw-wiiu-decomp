// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWizzrobeRoot.h"

namespace uking::ai {

void WizzrobeRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mMagicTargetIdx_s, "MagicTargetIdx");
    getStaticParam(&mStartASName_s, "StartASName");
    getStaticParam(&mStopASName_s, "StopASName");
    getAITreeVariable(&mWizzrobeMagicWeatherUnit_a, "WizzrobeMagicWeatherUnit");
}

BOTW_EXPORT(0x02988614, &WizzrobeRoot::loadParams_);

} // namespace uking::ai
