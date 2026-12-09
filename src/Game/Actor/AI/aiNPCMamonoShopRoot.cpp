// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCMamonoShopRoot.h"

namespace uking::ai {

void NPCMamonoShopRoot::loadParams_() {
    botw::abi::call<void>(0x027bdaacu, this); // uking::ai::NPCRoot::loadParams_
    getMapUnitParam(&mMamonoShopPlacement_m, "MamonoShopPlacement");
}

BOTW_EXPORT(0x027a6768, &NPCMamonoShopRoot::loadParams_);

} // namespace uking::ai
