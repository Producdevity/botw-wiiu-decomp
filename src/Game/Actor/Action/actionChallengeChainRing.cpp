// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChallengeChainRing.h"

namespace uking::action {

void ChallengeChainRing::loadParams_() {
    botw::abi::call<void>(0x020680acu, this); // uking::action::AppearFollowChallenge::loadParams_
    getMapUnitParam(&mChainRingOrbitSpeed_m, "ChainRingOrbitSpeed");
    getMapUnitParam(&mIsFirstNode_m, "IsFirstNode");
}

BOTW_EXPORT(0x0206ee54, &ChallengeChainRing::loadParams_);

} // namespace uking::action
