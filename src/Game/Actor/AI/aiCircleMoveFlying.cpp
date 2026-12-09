// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCircleMoveFlying.h"

namespace uking::ai {

void CircleMoveFlying::loadParams_() {
    botw::abi::call<void>(0x025482bcu, this); // uking::ai::CircleMoveInFluid::loadParams_
    getStaticParam(&mIsCheckSafetyAreaRadius_s, "IsCheckSafetyAreaRadius");
    getStaticParam(&mIsUseHomePos_s, "IsUseHomePos");
}

BOTW_EXPORT(0x02548c98, &CircleMoveFlying::loadParams_);

} // namespace uking::ai
