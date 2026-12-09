// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AssassinBossRoot::loadParams_() {
    botw::abi::call<void>(0x024f6a10u, this); // uking::ai::AssassinBossRootBase::loadParams_
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mBattleAvoidNum_s, "BattleAvoidNum");
}

BOTW_EXPORT(0x024f3ef0, &AssassinBossRoot::loadParams_);

BOTW_EXPORT(0x024f57c8, &aiHandlePendingChildChange);

} // namespace uking::ai
