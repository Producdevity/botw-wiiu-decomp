// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonBeastWeakPoint.h"

namespace uking::action {

void ForkGanonBeastWeakPoint::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mTargetSlotIdx_s, "TargetSlotIdx");
    getAITreeVariable(&mIsWeakPointAppearMode_a, "IsWeakPointAppearMode");
    getAITreeVariable(&mWeakPointActiveFlag_a, "WeakPointActiveFlag");
    getAITreeVariable(&mWeakPointAliveFlag_a, "WeakPointAliveFlag");
}

BOTW_EXPORT(0x022094c8, &ForkGanonBeastWeakPoint::loadParams_);

} // namespace uking::action
