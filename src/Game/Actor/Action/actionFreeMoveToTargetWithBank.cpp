// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreeMoveToTargetWithBank.h"

namespace uking::action {

void FreeMoveToTargetWithBank::loadParams_() {
    botw::abi::call<void>(0x0222f33cu, this); // uking::action::FreeMoveToTarget::loadParams_
    getStaticParam(&mBankAngleMax_s, "BankAngleMax");
    getStaticParam(&mLimitMoveAngle4Bank_s, "LimitMoveAngle4Bank");
}

BOTW_EXPORT(0x02230af4, &FreeMoveToTargetWithBank::loadParams_);

} // namespace uking::action
