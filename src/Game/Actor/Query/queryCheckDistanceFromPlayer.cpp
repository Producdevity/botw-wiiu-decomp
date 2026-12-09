// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckDistanceFromPlayer.h"

namespace uking::query {

void CheckDistanceFromPlayer::loadParams() { getDynamicParam(&mBorder, "Border"); }

BOTW_EXPORT_OVERLOAD(0x02a52730, void (CheckDistanceFromPlayer::*)(),
                     &CheckDistanceFromPlayer::loadParams);

} // namespace uking::query
