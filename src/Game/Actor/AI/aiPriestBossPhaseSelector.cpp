// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossPhaseSelector.h"

namespace uking::ai {

void PriestBossPhaseSelector::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this); // base::loadParams_
    getStaticParam(&mIsSelectOnlyOnce_s, "IsSelectOnlyOnce");
}

BOTW_EXPORT(0x0283af50, &PriestBossPhaseSelector::loadParams_);

} // namespace uking::ai
