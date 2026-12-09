// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossClonesSpawn.h"

namespace uking::action {

void PriestBossClonesSpawn::loadParams_() {
    botw::abi::call<void>(0x0208d074u, this); // base::loadParams_
    getStaticParam(&mASNameForAITree_s, "ASNameForAITree");
    getDynamicParam(&mDelayFrame_d, "DelayFrame");
}

BOTW_EXPORT(0x023638d0, &PriestBossClonesSpawn::loadParams_);

} // namespace uking::action
