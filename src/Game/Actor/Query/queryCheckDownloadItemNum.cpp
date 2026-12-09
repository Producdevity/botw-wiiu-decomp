// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckDownloadItemNum.h"

namespace uking::query {

void CheckDownloadItemNum::loadParams() {
    getDynamicParam(&mCheckNum, "CheckNum");
    getDynamicParam(&mIsUnityCheckBomb, "IsUnityCheckBomb");
}

void CheckDownloadItemNum::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CheckNum");
    loadBool(arg.param_accessor, "IsUnityCheckBomb");
}

BOTW_EXPORT_OVERLOAD(0x02a532c4, void (CheckDownloadItemNum::*)(const evfl::QueryArg&),
                     &CheckDownloadItemNum::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5334c, void (CheckDownloadItemNum::*)(),
                     &CheckDownloadItemNum::loadParams);

} // namespace uking::query
