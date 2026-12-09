// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossBigFlameBall.h"

namespace uking::ai {

void SiteBossBigFlameBall::loadParams_() {
    botw::abi::call<void>(0x028b1a38u, this); // uking::ai::SiteBossFlameBall::loadParams_
    getStaticParam(&mDestOffset_s, "DestOffset");
    getStaticParam(&mDestOffset1_s, "DestOffset1");
    getMapUnitParam(&mSpeed_m, "Speed");
    getMapUnitParam(&mRotOffset_m, "RotOffset");
}

BOTW_EXPORT(0x028ab6fc, &SiteBossBigFlameBall::loadParams_);

} // namespace uking::ai
