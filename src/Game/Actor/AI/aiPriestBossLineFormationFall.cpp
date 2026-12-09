// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossLineFormationFall.h"

namespace uking::ai {

void PriestBossLineFormationFall::loadParams_() {
    botw::abi::call<void>(0x0281bfc0u, this); // base::loadParams_
    getStaticParam(&mWarpHightOffset_s, "WarpHightOffset");
}

BOTW_EXPORT(0x0282c464, &PriestBossLineFormationFall::loadParams_);

} // namespace uking::ai
