// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonBeamOnFloor.h"

namespace uking::ai {

void GanonBeamOnFloor::loadParams_() {
    botw::abi::call<void>(0x02724aa4u,
                          this); // uking::ai::LastBossShootNormalArrowRoot::loadParams_
    getStaticParam(&mTurnStartAng_s, "TurnStartAng");
    getStaticParam(&mKeepMinDist_s, "KeepMinDist");
    getStaticParam(&mTurnRate_s, "TurnRate");
    getStaticParam(&mWalkAS_s, "WalkAS");
    getStaticParam(&mTurnAS_s, "TurnAS");
}

BOTW_EXPORT(0x02635fb0, &GanonBeamOnFloor::loadParams_);

} // namespace uking::ai
