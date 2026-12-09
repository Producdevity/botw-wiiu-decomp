// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPlayerWeaponFired.h"

namespace uking::query {

void CheckPlayerWeaponFired::loadParams() { getDynamicParam(&mCheckFireType, "CheckFireType"); }

void CheckPlayerWeaponFired::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CheckFireType");
}

BOTW_EXPORT_OVERLOAD(0x02a72e28, void (CheckPlayerWeaponFired::*)(const evfl::QueryArg&),
                     &CheckPlayerWeaponFired::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a72e6c, void (CheckPlayerWeaponFired::*)(),
                     &CheckPlayerWeaponFired::loadParams);

} // namespace uking::query
