// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckRoad.h"

namespace uking::query {

void CheckRoad::loadParams() { getDynamicParam(&mRoadId, "RoadId"); }

void CheckRoad::loadParams(const evfl::QueryArg& arg) { loadString(arg.param_accessor, "RoadId"); }

BOTW_EXPORT_OVERLOAD(0x02a768fc, void (CheckRoad::*)(const evfl::QueryArg&),
                     &CheckRoad::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a76940, void (CheckRoad::*)(), &CheckRoad::loadParams);

} // namespace uking::query
