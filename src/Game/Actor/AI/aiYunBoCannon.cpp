// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiYunBoCannon.h"

namespace uking::ai {

void YunBoCannon::loadParams_() {
    botw::abi::call<void>(0x02512b40u, this); // uking::ai::BigCannon::loadParams_
    getStaticParam(&mReturnAnchorName_s, "ReturnAnchorName");
    getMapUnitParam(&mCannonSpot_m, "CannonSpot");
    getMapUnitParam(&mActorName_m, "ActorName");
}

BOTW_EXPORT(0x029a3d8c, &YunBoCannon::loadParams_);

} // namespace uking::ai
