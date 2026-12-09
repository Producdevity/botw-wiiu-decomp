// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryComparePlayerMaxHeart.h"

namespace uking::query {

void ComparePlayerMaxHeart::loadParams() { getDynamicParam(&mThreshold, "Threshold"); }

void ComparePlayerMaxHeart::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

BOTW_EXPORT_OVERLOAD(0x02a84f40, void (ComparePlayerMaxHeart::*)(const evfl::QueryArg&),
                     &ComparePlayerMaxHeart::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a84f84, void (ComparePlayerMaxHeart::*)(),
                     &ComparePlayerMaxHeart::loadParams);

} // namespace uking::query
