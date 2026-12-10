// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckVacancyItem.h"

namespace uking::query {

s32 CheckVacancyItem::doQuery() {
#if BOTW_GUEST_LAYOUT
    const s32 count = botw::abi::call<s32>(0x033922d4u);
    return count >= static_cast<s32>(*mCount) ? 1 : 0;
#else
    return 0;
#endif
}

void CheckVacancyItem::loadParams() { getDynamicParam(&mCount, "Count"); }

void CheckVacancyItem::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Count");
}

BOTW_EXPORT(0x02a7e8d8, &CheckVacancyItem::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a7e91c, void (CheckVacancyItem::*)(const evfl::QueryArg&),
                     &CheckVacancyItem::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a7e960, void (CheckVacancyItem::*)(), &CheckVacancyItem::loadParams);

} // namespace uking::query
