// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckDownloadItemNum.h"

namespace uking::query {

s32 CheckDownloadItemNum::doQuery() {
#if BOTW_GUEST_LAYOUT
    s32 count = botw::abi::call<s32>(0x0307b5b0u);
    const u8 check_bomb = *botw::guest_to_host<const u8>(mIsUnityCheckBomb.raw());
    if (check_bomb != 0 && botw::abi::call<s32>(0x02e19384u, 0) != 0)
        count = -1;
    const s32 target = static_cast<s32>(*mCheckNum);
    if (count < target)
        return 2;
    if (count > target)
        return 0;
    return 1;
#else
    return 0;
#endif
}

void CheckDownloadItemNum::loadParams() {
    getDynamicParam(&mCheckNum, "CheckNum");
    getDynamicParam(&mIsUnityCheckBomb, "IsUnityCheckBomb");
}

void CheckDownloadItemNum::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CheckNum");
    loadBool(arg.param_accessor, "IsUnityCheckBomb");
}

BOTW_EXPORT(0x02a53244, &CheckDownloadItemNum::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a532c4, void (CheckDownloadItemNum::*)(const evfl::QueryArg&),
                     &CheckDownloadItemNum::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5334c, void (CheckDownloadItemNum::*)(),
                     &CheckDownloadItemNum::loadParams);

} // namespace uking::query
