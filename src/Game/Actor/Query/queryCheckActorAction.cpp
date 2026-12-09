// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckActorAction.h"

namespace uking::query {

void CheckActorAction::loadParams() { getDynamicParam(&mActionName, "ActionName"); }

void CheckActorAction::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "ActionName");
}

BOTW_EXPORT_OVERLOAD(0x02a45f64, void (CheckActorAction::*)(const evfl::QueryArg&),
                     &CheckActorAction::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a45fa8, void (CheckActorAction::*)(), &CheckActorAction::loadParams);

} // namespace uking::query
