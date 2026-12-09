// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHorseGetOff.h"

namespace uking::action {

void PlayerHorseGetOff::loadParams_() { getStaticParam(&mSideFallSpeed_s, "SideFallSpeed"); }

BOTW_EXPORT(0x02c9c45c, &PlayerHorseGetOff::loadParams_);

} // namespace uking::action
