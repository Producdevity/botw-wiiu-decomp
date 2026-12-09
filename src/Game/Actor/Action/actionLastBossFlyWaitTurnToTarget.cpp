// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossFlyWaitTurnToTarget.h"

namespace uking::action {

void LastBossFlyWaitTurnToTarget::loadParams_() {
    botw::abi::call<void>(0x022d1254u, this); // uking::action::LastBossFlyWait::loadParams_
    getStaticParam(&mTurnStartDiffAng_s, "TurnStartDiffAng");
    getStaticParam(&mTurnRate_s, "TurnRate");
    getStaticParam(&mTurnASName_s, "TurnASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x022d1ca4, &LastBossFlyWaitTurnToTarget::loadParams_);

} // namespace uking::action
