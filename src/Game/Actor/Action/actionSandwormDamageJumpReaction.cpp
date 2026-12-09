// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormDamageJumpReaction.h"

namespace uking::action {

void SandwormDamageJumpReaction::loadParams_() {
    getStaticParam(&mTargetSandOffset_s, "TargetSandOffset");
    getStaticParam(&mSandOffsetSpeed_s, "SandOffsetSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mReduceGravityRate_s, "ReduceGravityRate");
    getStaticParam(&mReduceRotRate_s, "ReduceRotRate");
    getStaticParam(&mWaitASFinish_s, "WaitASFinish");
    getStaticParam(&mWaitSandOffset_s, "WaitSandOffset");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x023942d4, &SandwormDamageJumpReaction::loadParams_);

} // namespace uking::action
