// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckEquipArmorSeriesType.h"

namespace uking::query {

void CheckEquipArmorSeriesType::loadParams() {
    getDynamicParam(&mCheckHead, "CheckHead");
    getDynamicParam(&mCheckUpper, "CheckUpper");
    getDynamicParam(&mCheckLower, "CheckLower");
    getDynamicParam(&mCheckType, "CheckType");
}

void CheckEquipArmorSeriesType::loadParams(const evfl::QueryArg& arg) {
    loadBool(arg.param_accessor, "CheckHead");
    loadBool(arg.param_accessor, "CheckUpper");
    loadBool(arg.param_accessor, "CheckLower");
    loadString(arg.param_accessor, "CheckType");
}

BOTW_EXPORT_OVERLOAD(0x02a572f0, void (CheckEquipArmorSeriesType::*)(const evfl::QueryArg&),
                     &CheckEquipArmorSeriesType::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a573b8, void (CheckEquipArmorSeriesType::*)(),
                     &CheckEquipArmorSeriesType::loadParams);

} // namespace uking::query
