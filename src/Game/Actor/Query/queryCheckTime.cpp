// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckTime.h"

namespace uking::query {

void CheckTime::loadParams() {
    getDynamicParam(&mHour, "Hour");
    getDynamicParam(&mMinute, "Minute");
    getDynamicParam(&mConditionType, "ConditionType");
}

void CheckTime::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Hour");
    loadInt(arg.param_accessor, "Minute");
    loadString(arg.param_accessor, "ConditionType");
}

BOTW_EXPORT_OVERLOAD(0x02a7c2ec, void (CheckTime::*)(const evfl::QueryArg&),
                     &CheckTime::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a7c394, void (CheckTime::*)(), &CheckTime::loadParams);

} // namespace uking::query
