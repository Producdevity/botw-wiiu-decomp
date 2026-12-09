// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFlyingEnemyDiagonallyKeepMove.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void FlyingEnemyDiagonallyKeepMove::loadParams_() {
    botw::abi::call<void>(0x026197f0u, this); // uking::ai::FlyingEnemySideKeepMove::loadParams_
    getStaticParam(&mDiagAngle_s, "DiagAngle");
}

void FlyingEnemyDiagonallyKeepMove::leave_() { botw::abi::call<void>(0x026197ecu, this); }

BOTW_EXPORT(0x026162dc, &FlyingEnemyDiagonallyKeepMove::loadParams_);

BOTW_EXPORT(0x0261627c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02619318u>);
BOTW_EXPORT(0x026162d8, &FlyingEnemyDiagonallyKeepMove::leave_);
BOTW_EXPORT(0x026165d4, &aiHandlePendingChildChange);

} // namespace uking::ai
