// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDestinationTurnRefActor.h"

namespace uking::action {

void PlayerDestinationTurnRefActor::loadParams_() { getDynamicParam(&mUniqName_d, "UniqName"); }

BOTW_EXPORT(0x02c82ff8, &PlayerDestinationTurnRefActor::loadParams_);

} // namespace uking::action
