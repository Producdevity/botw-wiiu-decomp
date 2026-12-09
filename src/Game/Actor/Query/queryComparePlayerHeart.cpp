// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryComparePlayerHeart.h"

namespace uking::query {

void ComparePlayerHeart::loadParams() { getDynamicParam(&mThreshold, "Threshold"); }

void ComparePlayerHeart::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

BOTW_EXPORT_OVERLOAD(0x02a84614, void (ComparePlayerHeart::*)(const evfl::QueryArg&),
                     &ComparePlayerHeart::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a84658, void (ComparePlayerHeart::*)(), &ComparePlayerHeart::loadParams);

} // namespace uking::query
