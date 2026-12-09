// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckIsOpenItemCategory.h"

namespace uking::query {

void CheckIsOpenItemCategory::loadParams() { getDynamicParam(&mCategory, "Category"); }

void CheckIsOpenItemCategory::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Category");
}

BOTW_EXPORT_OVERLOAD(0x02a643ac, void (CheckIsOpenItemCategory::*)(const evfl::QueryArg&),
                     &CheckIsOpenItemCategory::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a643f0, void (CheckIsOpenItemCategory::*)(),
                     &CheckIsOpenItemCategory::loadParams);

} // namespace uking::query
