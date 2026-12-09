// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossBeamExplode.h"

namespace uking::ai {

void PriestBossBeamExplode::loadParams_() {
    botw::abi::call<void>(0x0250cc00u, this); // base::loadParams_
    getStaticParam(&mMaxDistance_s, "MaxDistance");
    getStaticParam(&mMaxDistanceChangeableBorder_s, "MaxDistanceChangeableBorder");
    getStaticParam(&mMaxDistanceChangeableRevise_s, "MaxDistanceChangeableRevise");
}

BOTW_EXPORT(0x0280eab8, &PriestBossBeamExplode::loadParams_);

} // namespace uking::ai
