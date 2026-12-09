// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsSoldOut.h"

namespace uking::query {

void IsSoldOut::loadParams() { getDynamicParam(&mTableName, "TableName"); }

void IsSoldOut::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "TableName");
}

BOTW_EXPORT_OVERLOAD(0x02aa1d78, void (IsSoldOut::*)(const evfl::QueryArg&),
                     &IsSoldOut::loadParams);
BOTW_EXPORT_OVERLOAD(0x02aa1dbc, void (IsSoldOut::*)(), &IsSoldOut::loadParams);

} // namespace uking::query
