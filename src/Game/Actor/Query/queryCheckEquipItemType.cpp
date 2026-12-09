// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckEquipItemType.h"

namespace uking::query {

void CheckEquipItemType::loadParams() {
    getDynamicParam(&mCheckTargetActorName, "CheckTargetActorName");
}

void CheckEquipItemType::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "CheckTargetActorName");
}

BOTW_EXPORT_OVERLOAD(0x02a58938, void (CheckEquipItemType::*)(const evfl::QueryArg&),
                     &CheckEquipItemType::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5897c, void (CheckEquipItemType::*)(), &CheckEquipItemType::loadParams);

} // namespace uking::query
