// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryComparePlayerOriginalHeart.h"

namespace uking::query {

void ComparePlayerOriginalHeart::loadParams() { getDynamicParam(&mThreshold, "Threshold"); }

void ComparePlayerOriginalHeart::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

BOTW_EXPORT_OVERLOAD(0x02a86200, void (ComparePlayerOriginalHeart::*)(const evfl::QueryArg&),
                     &ComparePlayerOriginalHeart::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a86244, void (ComparePlayerOriginalHeart::*)(),
                     &ComparePlayerOriginalHeart::loadParams);

} // namespace uking::query
