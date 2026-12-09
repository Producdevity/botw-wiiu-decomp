// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckStarter.h"

namespace uking::query {

void CheckStarter::loadParams() {
    getDynamicParam(&mActorName, "ActorName");
    getDynamicParam(&mUniqueName, "UniqueName");
}

void CheckStarter::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "ActorName");
    loadString(arg.param_accessor, "UniqueName");
}

BOTW_EXPORT_OVERLOAD(0x02a7acd8, void (CheckStarter::*)(const evfl::QueryArg&),
                     &CheckStarter::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a7ad60, void (CheckStarter::*)(), &CheckStarter::loadParams);

} // namespace uking::query
