// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreeMoveToTarget.h"

namespace uking::action {

void FreeMoveToTarget::loadParams_() {
    botw::abi::call<void>(0x0222aadcu, this); // uking::action::FreeMove::loadParams_
    getStaticParam(&mTargetUpdateInterval_s, "TargetUpdateInterval");
    getStaticParam(&mFinishRadius_s, "FinishRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0222f33c, &FreeMoveToTarget::loadParams_);

} // namespace uking::action
