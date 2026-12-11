// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckCurseRRetryEverOnce.h"

namespace uking::query {

s32 CheckCurseRRetryEverOnce::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x10463804u);
    if (!mgr)
        return 0;
    const u32 idx = static_cast<u32>(static_cast<s32>(*mCurseRType));
    if (idx > 3u)
        return 0;
    const u8 mapped = botw::guest_to_host<const u8>(0x1018c250u)[idx];
    const s32 count =
        botw::abi::call<s32>(0x02a3a760u, botw::guest_to_host<void>(mgr), static_cast<u32>(mapped));
    return count > 0 ? 1 : 0;
#else
    return 0;
#endif
}

void CheckCurseRRetryEverOnce::loadParams() { getDynamicParam(&mCurseRType, "CurseRType"); }

void CheckCurseRRetryEverOnce::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CurseRType");
}

BOTW_EXPORT(0x02a4f24c, &CheckCurseRRetryEverOnce::doQuery);

BOTW_EXPORT_OVERLOAD(0x02a4f2bc, void (CheckCurseRRetryEverOnce::*)(const evfl::QueryArg&),
                     &CheckCurseRRetryEverOnce::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a4f300, void (CheckCurseRRetryEverOnce::*)(),
                     &CheckCurseRRetryEverOnce::loadParams);

} // namespace uking::query
