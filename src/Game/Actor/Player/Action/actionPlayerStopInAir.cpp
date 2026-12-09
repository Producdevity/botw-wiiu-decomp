// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerStopInAir.h"

namespace uking::action {

void PlayerStopInAir::loadParams_() { getDynamicParam(&mNoFixed_d, "NoFixed"); }

BOTW_EXPORT(0x02cde4a0, &PlayerStopInAir::loadParams_);

} // namespace uking::action
