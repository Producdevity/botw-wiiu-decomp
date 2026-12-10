// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckWeaponVacancyItem.h"

namespace uking::query {

s32 CheckWeaponVacancyItem::doQuery() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> weapon_name(botw::guest_rodata_cstr("Weapon_Sword_001"));
    return botw::abi::call<s32>(0x0339c698u, weapon_name.ptr(), static_cast<s32>(*mCount));
#else
    return 0;
#endif
}

void CheckWeaponVacancyItem::loadParams() { getDynamicParam(&mCount, "Count"); }

void CheckWeaponVacancyItem::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Count");
}

BOTW_EXPORT(0x02a7f9f4, &CheckWeaponVacancyItem::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a7fa38, void (CheckWeaponVacancyItem::*)(const evfl::QueryArg&),
                     &CheckWeaponVacancyItem::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a7fa7c, void (CheckWeaponVacancyItem::*)(),
                     &CheckWeaponVacancyItem::loadParams);

} // namespace uking::query
