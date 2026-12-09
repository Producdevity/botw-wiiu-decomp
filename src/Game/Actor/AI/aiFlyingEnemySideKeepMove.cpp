// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFlyingEnemySideKeepMove.h"

namespace uking::ai {

void FlyingEnemySideKeepMove::loadParams_() {
    botw::abi::call<void>(0x02618190u, this); // uking::ai::FlyingEnemyDistanceKeepMove::loadParams_
    getStaticParam(&mSideDirType_s, "SideDirType");
}

BOTW_EXPORT(0x026197f0, &FlyingEnemySideKeepMove::loadParams_);

} // namespace uking::ai
