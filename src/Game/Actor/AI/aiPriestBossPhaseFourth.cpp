// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossPhaseFourth.h"

namespace uking::ai {

void PriestBossPhaseFourth::loadParams_() {
    botw::abi::call<void>(0x028354c8u, this); // uking::ai::PriestBossPhase::loadParams_
    getStaticParam(&mSimAtkMax_s, "SimAtkMax");
    getStaticParam(&mBowEquipMax_s, "BowEquipMax");
    getStaticParam(&mRespawnSpan_s, "RespawnSpan");
}

BOTW_EXPORT(0x02838860, &PriestBossPhaseFourth::loadParams_);

} // namespace uking::ai
