// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalFollowTarget.h"

namespace uking::ai {

void AnimalFollowTarget::loadParams_() {
    botw::abi::call<void>(0x026b40f0u, this); // uking::ai::HorseFollow::loadParams_
    getStaticParam(&mUseLocalOffsetType_s, "UseLocalOffsetType");
}

BOTW_EXPORT(0x024d4a0c, &AnimalFollowTarget::loadParams_);

} // namespace uking::ai
