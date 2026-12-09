// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossActorGiantFouthRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossActorGiantFouthRoot::loadParams_() {
    botw::abi::call<void>(0x02804a60u, this); // uking::ai::PriestBossActorGiantRoot::loadParams_
    getStaticParam(&mStompDistance_s, "StompDistance");
    getStaticParam(&mStompInAreaTimer_s, "StompInAreaTimer");
    getStaticParam(&mStompAction_s, "StompAction");
    getStaticParam(&mStompAlwaysChange_s, "StompAlwaysChange");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossActorGiantFouthRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0280320cu, this, heap);
}

void PriestBossActorGiantFouthRoot::leave_() { botw::abi::call<void>(0x02804a28u, this); }

BOTW_EXPORT(0x02800ee8, &PriestBossActorGiantFouthRoot::loadParams_);

BOTW_EXPORT(0x02800e30, &PriestBossActorGiantFouthRoot::init_);
BOTW_EXPORT(0x02800ee4, &PriestBossActorGiantFouthRoot::leave_);
BOTW_EXPORT(0x028015d0, &aiHandlePendingChildChange);

} // namespace uking::ai
