// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFlyingEnemyDiagonallyKeepMove.h"

namespace uking::ai {

void FlyingEnemyDiagonallyKeepMove::loadParams_() {
    botw::abi::call<void>(0x026197f0u, this); // uking::ai::FlyingEnemySideKeepMove::loadParams_
    getStaticParam(&mDiagAngle_s, "DiagAngle");
}

BOTW_EXPORT(0x026162dc, &FlyingEnemyDiagonallyKeepMove::loadParams_);

} // namespace uking::ai
