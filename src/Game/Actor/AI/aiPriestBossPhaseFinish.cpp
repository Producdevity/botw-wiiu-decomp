// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossPhaseFinish.h"

namespace uking::ai {

void PriestBossPhaseFinish::loadParams_() {
    botw::abi::call<void>(0x028354c8u, this); // uking::ai::PriestBossPhase::loadParams_
    getStaticParam(&mStartDemoDelayFrames_s, "StartDemoDelayFrames");
    getMapUnitParam(&mPriestBossStartPhase_m, "PriestBossStartPhase");
}

BOTW_EXPORT(0x02836a0c, &PriestBossPhaseFinish::loadParams_);

} // namespace uking::ai
