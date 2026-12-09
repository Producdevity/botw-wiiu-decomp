// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRandomSelectTwoAction.h"

namespace uking::ai {

void RandomSelectTwoAction::loadParams_() {
    botw::abi::call<void>(0x0284d5a4u, this); // uking::ai::RandomSelectTwoActionBase::loadParams_
    getStaticParam(&mTransitionRateToA_s, "TransitionRateToA");
}

BOTW_EXPORT(0x0284d064, &RandomSelectTwoAction::loadParams_);

} // namespace uking::ai
