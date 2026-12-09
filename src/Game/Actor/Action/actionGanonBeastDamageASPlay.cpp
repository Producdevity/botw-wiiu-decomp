// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonBeastDamageASPlay.h"

namespace uking::action {

void GanonBeastDamageASPlay::loadParams_() {
    botw::abi::call<void>(0x021eb0e8u, this); // base::loadParams_
    getStaticParam(&mIsStateChange_s, "IsStateChange");
    getAITreeVariable(&mLastDamageWeakPointIdx_a, "LastDamageWeakPointIdx");
}

BOTW_EXPORT(0x0223e68c, &GanonBeastDamageASPlay::loadParams_);

} // namespace uking::action
