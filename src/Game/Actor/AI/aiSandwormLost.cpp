// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSandwormLost.h"

namespace uking::ai {

void SandwormLost::loadParams_() {
    botw::abi::call<void>(0x025baa68u, this); // uking::ai::EnemyLost::loadParams_
    getStaticParam(&mDiveSandOffset_s, "DiveSandOffset");
}

BOTW_EXPORT(0x02883840, &SandwormLost::loadParams_);

} // namespace uking::ai
