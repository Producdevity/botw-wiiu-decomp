// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossPhaseFourth.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossPhaseFourth::loadParams_() {
    botw::abi::call<void>(0x028354c8u, this); // uking::ai::PriestBossPhase::loadParams_
    getStaticParam(&mSimAtkMax_s, "SimAtkMax");
    getStaticParam(&mBowEquipMax_s, "BowEquipMax");
    getStaticParam(&mRespawnSpan_s, "RespawnSpan");
}

bool PriestBossPhaseFourth::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02834c04u, this, heap);
}

BOTW_EXPORT(0x02838860, &PriestBossPhaseFourth::loadParams_);

BOTW_EXPORT(0x02838604, &PriestBossPhaseFourth::init_);
BOTW_EXPORT(0x028389bc, &aiHandlePendingChildChange);

} // namespace uking::ai
