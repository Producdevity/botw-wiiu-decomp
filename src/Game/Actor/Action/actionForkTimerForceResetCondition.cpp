// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkTimerForceResetCondition.h"

namespace uking::action {

void ForkTimerForceResetCondition::loadParams_() {
    botw::abi::call<void>(0x02225540u, this); // base::loadParams_
    getStaticParam(&mResetCondition_s, "ResetCondition");
}

BOTW_EXPORT(0x02225e5c, &ForkTimerForceResetCondition::loadParams_);

} // namespace uking::action
