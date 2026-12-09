// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDieHomeRun.h"

namespace uking::action {

void DieHomeRun::loadParams_() {
    botw::abi::call<void>(0x0215faccu, this); // base::loadParams_
    getStaticParam(&mToStarHeight_s, "ToStarHeight");
    getStaticParam(&mFallHeight_s, "FallHeight");
}

BOTW_EXPORT(0x02160d18, &DieHomeRun::loadParams_);

} // namespace uking::action
