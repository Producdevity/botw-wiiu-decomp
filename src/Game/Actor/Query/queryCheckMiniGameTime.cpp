// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckMiniGameTime.h"

namespace uking::query {

void CheckMiniGameTime::loadParams() {
    getDynamicParam(&mMinute, "Minute");
    getDynamicParam(&mSecond, "Second");
    getDynamicParam(&mConditionType, "ConditionType");
}

void CheckMiniGameTime::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Minute");
    loadInt(arg.param_accessor, "Second");
    loadInt(arg.param_accessor, "ConditionType");
}

BOTW_EXPORT_OVERLOAD(0x02a6897c, void (CheckMiniGameTime::*)(const evfl::QueryArg&),
                     &CheckMiniGameTime::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a68a24, void (CheckMiniGameTime::*)(), &CheckMiniGameTime::loadParams);

} // namespace uking::query
