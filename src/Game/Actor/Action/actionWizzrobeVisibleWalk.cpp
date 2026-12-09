// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWizzrobeVisibleWalk.h"

namespace uking::action {

void WizzrobeVisibleWalk::loadParams_() {
    botw::abi::call<void>(0x022e139cu, this); // base::loadParams_
    getStaticParam(&mAddTargetDist_s, "AddTargetDist");
    getStaticParam(&mFailMoveTimer_s, "FailMoveTimer");
    getStaticParam(&mIsCheckAnmSeqCancel_s, "IsCheckAnmSeqCancel");
    getStaticParam(&mIsNoBrake_s, "IsNoBrake");
}

BOTW_EXPORT(0x0246c84c, &WizzrobeVisibleWalk::loadParams_);

} // namespace uking::action
