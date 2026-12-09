// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutDash.h"

namespace uking::action {

void PlayerCutDash::loadParams_() { getStaticParam(&mSearchAngle_s, "SearchAngle"); }

BOTW_EXPORT(0x02c6d044, &PlayerCutDash::loadParams_);

} // namespace uking::action
