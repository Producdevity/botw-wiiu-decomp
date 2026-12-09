// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckLastDamageAttacker.h"

namespace uking::query {

void CheckLastDamageAttacker::loadParams() { getDynamicParam(&mName, "Name"); }

void CheckLastDamageAttacker::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "Name");
}

BOTW_EXPORT_OVERLOAD(0x02a659d8, void (CheckLastDamageAttacker::*)(const evfl::QueryArg&),
                     &CheckLastDamageAttacker::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a65a1c, void (CheckLastDamageAttacker::*)(),
                     &CheckLastDamageAttacker::loadParams);

} // namespace uking::query
