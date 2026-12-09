// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPlayerEquip.h"

namespace uking::query {

void CheckPlayerEquip::loadParams() { getDynamicParam(&mPlayerEquipType, "PlayerEquipType"); }

void CheckPlayerEquip::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "PlayerEquipType");
}

BOTW_EXPORT_OVERLOAD(0x02a6c8b8, void (CheckPlayerEquip::*)(const evfl::QueryArg&),
                     &CheckPlayerEquip::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a6c8fc, void (CheckPlayerEquip::*)(), &CheckPlayerEquip::loadParams);

} // namespace uking::query
