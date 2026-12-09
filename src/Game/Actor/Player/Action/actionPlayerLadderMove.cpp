// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderMove.h"

namespace uking::action {

void PlayerLadderMove::loadParams_() { getStaticParam(&mDownMoveSpeed_s, "DownMoveSpeed"); }

BOTW_EXPORT(0x02ca65e0, &PlayerLadderMove::loadParams_);

} // namespace uking::action
