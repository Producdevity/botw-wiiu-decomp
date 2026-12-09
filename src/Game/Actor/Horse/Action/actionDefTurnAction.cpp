// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionDefTurnAction.h"

namespace uking::action {

void DefTurnAction::loadParams_() {
    getStaticParam(&mWaitRotate_s, "WaitRotate");
    getStaticParam(&mRotateSpeed_s, "RotateSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x032c0f94, &DefTurnAction::loadParams_);

} // namespace uking::action
