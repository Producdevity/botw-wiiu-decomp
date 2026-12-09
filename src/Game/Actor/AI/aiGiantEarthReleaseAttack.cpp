// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGiantEarthReleaseAttack.h"

namespace uking::ai {

void GiantEarthReleaseAttack::loadParams_() {
    botw::abi::call<void>(0x0258d154u, this); // uking::ai::EarthReleaseAttack::loadParams_
    getStaticParam(&mStartHeight_s, "StartHeight");
    getStaticParam(&mStartDistFromTarget_s, "StartDistFromTarget");
    getAITreeVariable(&mKeepDistFromGround_a, "KeepDistFromGround");
    getAITreeVariable(&mIsArrivedAtDestination_a, "IsArrivedAtDestination");
    getAITreeVariable(&mDestinationPos_a, "DestinationPos");
}

BOTW_EXPORT(0x02652cc0, &GiantEarthReleaseAttack::loadParams_);

} // namespace uking::ai
