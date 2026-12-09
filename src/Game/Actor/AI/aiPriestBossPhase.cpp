// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossPhase.h"

namespace uking::ai {

void PriestBossPhase::loadParams_() {
    botw::abi::call<void>(0x02830000u, this); // uking::ai::PriestBossMeta::loadParams_
    getStaticParam(&mPercentLifeTransition_s, "PercentLifeTransition");
    getStaticParam(&mPercentLifePrevious_s, "PercentLifePrevious");
}

BOTW_EXPORT(0x028354c8, &PriestBossPhase::loadParams_);

} // namespace uking::ai
