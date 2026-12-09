// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMiniGolemRoot.h"

namespace uking::ai {

void MiniGolemRoot::loadParams_() {
    botw::abi::call<void>(0x02663b64u, this); // uking::ai::GolemRootBase::loadParams_
    getStaticParam(&mLiftDeadTime_s, "LiftDeadTime");
    getAITreeVariable(&mIsAllowReactionLift_a, "IsAllowReactionLift");
}

BOTW_EXPORT(0x02768de0, &MiniGolemRoot::loadParams_);

} // namespace uking::ai
