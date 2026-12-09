// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTreasureSpot.h"

namespace uking::ai {

void TreasureSpot::loadParams_() {
    botw::abi::call<void>(0x0255124cu, this); // uking::ai::CommonPickedItem::loadParams_
    getStaticParam(&mGetAttKeyForGuardian_s, "GetAttKeyForGuardian");
    getMapUnitParam(&mTresasureSpotType_m, "TresasureSpotType");
}

BOTW_EXPORT(0x0293f220, &TreasureSpot::loadParams_);

} // namespace uking::ai
