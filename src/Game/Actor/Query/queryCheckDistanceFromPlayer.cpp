// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckDistanceFromPlayer.h"

namespace uking::query {

void CheckDistanceFromPlayer::loadParams() { getDynamicParam(&mBorder, "Border"); }

void CheckDistanceFromPlayer::loadParams(const evfl::QueryArg& arg) {
    loadFloat(arg.param_accessor, "Border");
}

BOTW_EXPORT_OVERLOAD(0x02a526ec, void (CheckDistanceFromPlayer::*)(const evfl::QueryArg&),
                     &CheckDistanceFromPlayer::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a52730, void (CheckDistanceFromPlayer::*)(),
                     &CheckDistanceFromPlayer::loadParams);

} // namespace uking::query
