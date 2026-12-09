// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckCurrentMap.h"

namespace uking::query {

void CheckCurrentMap::loadParams() { getDynamicParam(&mMapName, "MapName"); }

void CheckCurrentMap::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "MapName");
}

BOTW_EXPORT_OVERLOAD(0x02a4e9c0, void (CheckCurrentMap::*)(const evfl::QueryArg&),
                     &CheckCurrentMap::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a4ea04, void (CheckCurrentMap::*)(), &CheckCurrentMap::loadParams);

} // namespace uking::query
