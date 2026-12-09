// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckVacancyItem.h"

namespace uking::query {

void CheckVacancyItem::loadParams() { getDynamicParam(&mCount, "Count"); }

void CheckVacancyItem::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Count");
}

BOTW_EXPORT_OVERLOAD(0x02a7e91c, void (CheckVacancyItem::*)(const evfl::QueryArg&),
                     &CheckVacancyItem::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a7e960, void (CheckVacancyItem::*)(), &CheckVacancyItem::loadParams);

} // namespace uking::query
