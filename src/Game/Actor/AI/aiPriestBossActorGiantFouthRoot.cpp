// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossActorGiantFouthRoot.h"

namespace uking::ai {

void PriestBossActorGiantFouthRoot::loadParams_() {
    botw::abi::call<void>(0x02804a60u, this); // uking::ai::PriestBossActorGiantRoot::loadParams_
    getStaticParam(&mStompDistance_s, "StompDistance");
    getStaticParam(&mStompInAreaTimer_s, "StompInAreaTimer");
    getStaticParam(&mStompAction_s, "StompAction");
    getStaticParam(&mStompAlwaysChange_s, "StompAlwaysChange");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

BOTW_EXPORT(0x02800ee8, &PriestBossActorGiantFouthRoot::loadParams_);

} // namespace uking::ai
