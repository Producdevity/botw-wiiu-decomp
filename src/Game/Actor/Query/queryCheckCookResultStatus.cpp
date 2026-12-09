// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckCookResultStatus.h"

namespace uking::query {

void CheckCookResultStatus::loadParams() {
    getDynamicParam(&mCheckType, "CheckType");
    getAITreeVariable(&mCurrentCookResultHolder, "CurrentCookResultHolder");
}

void CheckCookResultStatus::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CheckType");
}

BOTW_EXPORT_OVERLOAD(0x02a4dcb8, void (CheckCookResultStatus::*)(const evfl::QueryArg&),
                     &CheckCookResultStatus::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a4dcfc, void (CheckCookResultStatus::*)(),
                     &CheckCookResultStatus::loadParams);

} // namespace uking::query
