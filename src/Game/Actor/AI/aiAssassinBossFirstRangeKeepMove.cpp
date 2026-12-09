// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossFirstRangeKeepMove.h"

namespace uking::ai {

void AssassinBossFirstRangeKeepMove::loadParams_() {
    botw::abi::call<void>(0x025daeccu, this); // uking::ai::EnemyRangeKeepMove::loadParams_
    getStaticParam(&mNoMoveAnchorDist_s, "NoMoveAnchorDist");
    getStaticParam(&mAnchorName_s, "AnchorName");
}

BOTW_EXPORT(0x024f0a28, &AssassinBossFirstRangeKeepMove::loadParams_);

} // namespace uking::ai
