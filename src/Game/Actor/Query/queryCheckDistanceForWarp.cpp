// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckDistanceForWarp.h"

namespace uking::query {

s32 CheckDistanceForWarp::doQuery() {
#if BOTW_GUEST_LAYOUT
    u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x6Cu);
    return botw::abi::call<s32>(fn, this) != 0 ? 1 : 0;
#else
    return 0;
#endif
}

void CheckDistanceForWarp::loadParams() {
    getDynamicParam(&mWarpDestMapName, "WarpDestMapName");
    getDynamicParam(&mWarpDestPosName, "WarpDestPosName");
}

void CheckDistanceForWarp::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "WarpDestMapName");
    loadString(arg.param_accessor, "WarpDestPosName");
}

BOTW_EXPORT(0x02a517dc, &CheckDistanceForWarp::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a51824, void (CheckDistanceForWarp::*)(const evfl::QueryArg&),
                     &CheckDistanceForWarp::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a518ac, void (CheckDistanceForWarp::*)(),
                     &CheckDistanceForWarp::loadParams);

} // namespace uking::query
