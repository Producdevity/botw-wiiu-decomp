// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMoveToPosition.h"

namespace uking::action {

void GuardianMoveToPosition::loadParams_() {
    botw::abi::call<void>(0x0226ca64u, this); // base::loadParams_
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mDecelerate_s, "Decelerate");
    getDynamicParam(&mDynTargetPos_d, "DynTargetPos");
    getDynamicParam(&mDynStartPos_d, "DynStartPos");
}

BOTW_EXPORT(0x02276660, &GuardianMoveToPosition::loadParams_);

} // namespace uking::action
