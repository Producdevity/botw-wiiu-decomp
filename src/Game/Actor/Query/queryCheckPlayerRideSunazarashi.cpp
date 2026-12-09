// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPlayerRideSunazarashi.h"

namespace uking::query {

void CheckPlayerRideSunazarashi::loadParams() {
    getDynamicParam(&mSunazarashiType, "SunazarashiType");
    getDynamicParam(&mSunazarashiName, "SunazarashiName");
}

void CheckPlayerRideSunazarashi::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "SunazarashiType");
    loadString(arg.param_accessor, "SunazarashiName");
}

BOTW_EXPORT_OVERLOAD(0x02a6fd74, void (CheckPlayerRideSunazarashi::*)(const evfl::QueryArg&),
                     &CheckPlayerRideSunazarashi::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a6fdfc, void (CheckPlayerRideSunazarashi::*)(),
                     &CheckPlayerRideSunazarashi::loadParams);

} // namespace uking::query
