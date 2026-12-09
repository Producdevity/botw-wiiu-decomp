// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckElapsedTimeOfMiniGame.h"

namespace uking::query {

void CheckElapsedTimeOfMiniGame::loadParams() { getDynamicParam(&mThreshold, "Threshold"); }

void CheckElapsedTimeOfMiniGame::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

BOTW_EXPORT_OVERLOAD(0x02a5666c, void (CheckElapsedTimeOfMiniGame::*)(const evfl::QueryArg&),
                     &CheckElapsedTimeOfMiniGame::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a566b0, void (CheckElapsedTimeOfMiniGame::*)(),
                     &CheckElapsedTimeOfMiniGame::loadParams);

} // namespace uking::query
