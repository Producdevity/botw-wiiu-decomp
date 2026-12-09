// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseRiddenByNPC.h"

namespace uking::ai {

void HorseRiddenByNPC::loadParams_() {
    botw::abi::call<void>(0x032c1900u, this); // uking::ai::HorseRiddenByNPCBase::loadParams_
    getStaticParam(&mNavMeshCharacterScaleAtPrecise_s, "NavMeshCharacterScaleAtPrecise");
}

BOTW_EXPORT(0x026beadc, &HorseRiddenByNPC::loadParams_);

} // namespace uking::ai
