// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormTackleMove.h"

namespace uking::action {

void SandwormTackleMove::loadParams_() {
    botw::abi::call<void>(0x0241b7c4u, this); // base::loadParams_
    getStaticParam(&mTargetSandOffset_s, "TargetSandOffset");
    getStaticParam(&mSandOffsetSpeed_s, "SandOffsetSpeed");
    getStaticParam(&mEatRadius_s, "EatRadius");
    getStaticParam(&mEatNode_s, "EatNode");
    getStaticParam(&mEatOffset_s, "EatOffset");
}

BOTW_EXPORT(0x023985b0, &SandwormTackleMove::loadParams_);

} // namespace uking::action
