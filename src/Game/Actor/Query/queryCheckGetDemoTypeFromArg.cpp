// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckGetDemoTypeFromArg.h"

namespace uking::query {

void CheckGetDemoTypeFromArg::loadParams() {
    getDynamicParam(&mUseLastTryGetItemName, "UseLastTryGetItemName");
    getDynamicParam(&mCheckTargetActorName, "CheckTargetActorName");
}

void CheckGetDemoTypeFromArg::loadParams(const evfl::QueryArg& arg) {
    loadBool(arg.param_accessor, "UseLastTryGetItemName");
    loadString(arg.param_accessor, "CheckTargetActorName");
}

BOTW_EXPORT_OVERLOAD(0x02a61c10, void (CheckGetDemoTypeFromArg::*)(const evfl::QueryArg&),
                     &CheckGetDemoTypeFromArg::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a61c98, void (CheckGetDemoTypeFromArg::*)(),
                     &CheckGetDemoTypeFromArg::loadParams);

} // namespace uking::query
