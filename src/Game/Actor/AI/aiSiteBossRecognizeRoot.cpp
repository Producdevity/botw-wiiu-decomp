// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossRecognizeRoot.h"

namespace uking::ai {

void SiteBossRecognizeRoot::loadParams_() {
    botw::abi::call<void>(0x0271dcc4u, this); // uking::ai::LastBossRecognizeRoot::loadParams_
    getStaticParam(&mIgnoreWaprDistMax_s, "IgnoreWaprDistMax");
    getStaticParam(&mIsCheckChildDevice_s, "IsCheckChildDevice");
    getStaticParam(&mIgnoreWarpDistRetFromDamage_s, "IgnoreWarpDistRetFromDamage");
    getStaticParam(&mChaseDist_s, "ChaseDist");
    getStaticParam(&mChaseDistOffset_s, "ChaseDistOffset");
}

BOTW_EXPORT(0x028c2410, &SiteBossRecognizeRoot::loadParams_);

} // namespace uking::ai
