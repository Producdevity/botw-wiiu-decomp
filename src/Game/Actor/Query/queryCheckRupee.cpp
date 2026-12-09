// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckRupee.h"

namespace uking::query {

void CheckRupee::loadParams() { getDynamicParam(&mValue, "Value"); }

void CheckRupee::loadParams(const evfl::QueryArg& arg) { loadInt(arg.param_accessor, "Value"); }

BOTW_EXPORT_OVERLOAD(0x02a77258, void (CheckRupee::*)(const evfl::QueryArg&),
                     &CheckRupee::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a7729c, void (CheckRupee::*)(), &CheckRupee::loadParams);

} // namespace uking::query
