// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCGerudoQueenRoot.h"

namespace uking::ai {

void NPCGerudoQueenRoot::loadParams_() {
    botw::abi::call<void>(0x027bdaacu, this); // uking::ai::NPCRoot::loadParams_
    getMapUnitParam(&mIsOnHelmet_m, "IsOnHelmet");
}

BOTW_EXPORT(0x027a0738, &NPCGerudoQueenRoot::loadParams_);

} // namespace uking::ai
