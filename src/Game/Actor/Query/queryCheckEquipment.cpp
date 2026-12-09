// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckEquipment.h"

namespace uking::query {

void CheckEquipment::loadParams() { getDynamicParam(&mEquipItemName, "EquipItemName"); }

void CheckEquipment::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "EquipItemName");
}

BOTW_EXPORT_OVERLOAD(0x02a59670, void (CheckEquipment::*)(const evfl::QueryArg&),
                     &CheckEquipment::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a596b4, void (CheckEquipment::*)(), &CheckEquipment::loadParams);

} // namespace uking::query
