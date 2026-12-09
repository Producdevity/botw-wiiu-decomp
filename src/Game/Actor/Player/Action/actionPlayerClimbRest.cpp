// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerClimbRest.h"

namespace uking::action {

void PlayerClimbRest::loadParams_() { getStaticParam(&mEnergyClimb_s, "EnergyClimb"); }

BOTW_EXPORT(0x02c698d0, &PlayerClimbRest::loadParams_);

} // namespace uking::action
