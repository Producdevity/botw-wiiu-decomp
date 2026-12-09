// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysTurnUDLimit.h"

namespace uking::action {

void ForkAlwaysTurnUDLimit::loadParams_() {
    botw::abi::call<void>(0x021e70a0u, this); // base::loadParams_
    getStaticParam(&mLimitUD_s, "LimitUD");
}

BOTW_EXPORT(0x021e76b8, &ForkAlwaysTurnUDLimit::loadParams_);

} // namespace uking::action
