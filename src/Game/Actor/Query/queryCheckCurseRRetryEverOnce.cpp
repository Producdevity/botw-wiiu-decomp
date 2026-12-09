// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckCurseRRetryEverOnce.h"

namespace uking::query {

void CheckCurseRRetryEverOnce::loadParams() { getDynamicParam(&mCurseRType, "CurseRType"); }

void CheckCurseRRetryEverOnce::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CurseRType");
}

BOTW_EXPORT_OVERLOAD(0x02a4f2bc, void (CheckCurseRRetryEverOnce::*)(const evfl::QueryArg&),
                     &CheckCurseRRetryEverOnce::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a4f300, void (CheckCurseRRetryEverOnce::*)(),
                     &CheckCurseRRetryEverOnce::loadParams);

} // namespace uking::query
