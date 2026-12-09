// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasSpecificArmorSeries.h"

namespace uking::query {

void HasSpecificArmorSeries::loadParams() { getDynamicParam(&mSeriesType, "SeriesType"); }

void HasSpecificArmorSeries::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "SeriesType");
}

BOTW_EXPORT_OVERLOAD(0x02a910f8, void (HasSpecificArmorSeries::*)(const evfl::QueryArg&),
                     &HasSpecificArmorSeries::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a9113c, void (HasSpecificArmorSeries::*)(),
                     &HasSpecificArmorSeries::loadParams);

} // namespace uking::query
