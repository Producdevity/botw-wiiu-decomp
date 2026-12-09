// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossPhaseThird.h"

namespace uking::ai {

void PriestBossPhaseThird::loadParams_() {
    botw::abi::call<void>(0x028354c8u, this); // uking::ai::PriestBossPhase::loadParams_
    getStaticParam(&mBreakIronBallCount_s, "BreakIronBallCount");
}

BOTW_EXPORT(0x0283b754, &PriestBossPhaseThird::loadParams_);

} // namespace uking::ai
