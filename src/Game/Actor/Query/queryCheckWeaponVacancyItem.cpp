// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckWeaponVacancyItem.h"

namespace uking::query {

void CheckWeaponVacancyItem::loadParams() { getDynamicParam(&mCount, "Count"); }

void CheckWeaponVacancyItem::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Count");
}

BOTW_EXPORT_OVERLOAD(0x02a7fa38, void (CheckWeaponVacancyItem::*)(const evfl::QueryArg&),
                     &CheckWeaponVacancyItem::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a7fa7c, void (CheckWeaponVacancyItem::*)(),
                     &CheckWeaponVacancyItem::loadParams);

} // namespace uking::query
