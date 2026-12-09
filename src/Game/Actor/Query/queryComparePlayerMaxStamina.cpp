// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryComparePlayerMaxStamina.h"

namespace uking::query {

void ComparePlayerMaxStamina::loadParams() { getDynamicParam(&mThreshold, "Threshold"); }

void ComparePlayerMaxStamina::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

BOTW_EXPORT_OVERLOAD(0x02a858a8, void (ComparePlayerMaxStamina::*)(const evfl::QueryArg&),
                     &ComparePlayerMaxStamina::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a858ec, void (ComparePlayerMaxStamina::*)(),
                     &ComparePlayerMaxStamina::loadParams);

} // namespace uking::query
