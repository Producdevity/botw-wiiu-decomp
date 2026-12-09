// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHide.h"

namespace uking::action {

void PlayerHide::loadParams_() { getStaticParam(&mHidden_s, "Hidden"); }

BOTW_EXPORT(0x02c99494, &PlayerHide::loadParams_);

} // namespace uking::action
