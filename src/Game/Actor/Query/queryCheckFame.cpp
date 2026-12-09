// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckFame.h"

namespace uking::query {

void CheckFame::loadParams() { getDynamicParam(&mValue, "Value"); }

void CheckFame::loadParams(const evfl::QueryArg& arg) { loadInt(arg.param_accessor, "Value"); }

BOTW_EXPORT_OVERLOAD(0x02a5dd68, void (CheckFame::*)(const evfl::QueryArg&),
                     &CheckFame::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5ddac, void (CheckFame::*)(), &CheckFame::loadParams);

} // namespace uking::query
