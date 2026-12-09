// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckMapArea.h"

namespace uking::query {

void CheckMapArea::loadParams() { getDynamicParam(&mMapAreaName, "MapAreaName"); }

void CheckMapArea::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "MapAreaName");
}

BOTW_EXPORT_OVERLOAD(0x02a6721c, void (CheckMapArea::*)(const evfl::QueryArg&),
                     &CheckMapArea::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a67260, void (CheckMapArea::*)(), &CheckMapArea::loadParams);

} // namespace uking::query
