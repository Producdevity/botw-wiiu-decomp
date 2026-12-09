// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainsElectricBGCamera.h"

namespace uking::ai {

void RemainsElectricBGCamera::loadParams_() {
    botw::abi::call<void>(0x0284af88u, this); // base::loadParams_
    getStaticParam(&mParentActorName_s, "ParentActorName");
}

BOTW_EXPORT(0x0285b984, &RemainsElectricBGCamera::loadParams_);

} // namespace uking::ai
