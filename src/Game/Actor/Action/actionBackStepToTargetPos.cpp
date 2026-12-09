// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackStepToTargetPos.h"

namespace uking::action {

void BackStepToTargetPos::loadParams_() {
    botw::abi::call<void>(0x020fb878u, this); // uking::action::BackStepToTarget::loadParams_
    getStaticParam(&mIsJumpHeightFromHigherPos_s, "IsJumpHeightFromHigherPos");
    getStaticParam(&mStartAS_s, "StartAS");
    getStaticParam(&mLoopAS_s, "LoopAS");
    getStaticParam(&mPreLandAS_s, "PreLandAS");
    getStaticParam(&mEndAS_s, "EndAS");
}

BOTW_EXPORT(0x020fd25c, &BackStepToTargetPos::loadParams_);

} // namespace uking::action
