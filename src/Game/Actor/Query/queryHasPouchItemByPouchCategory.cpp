// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasPouchItemByPouchCategory.h"

namespace uking::query {

void HasPouchItemByPouchCategory::loadParams() {
    getDynamicParam(&mCategory, "Category");
    getDynamicParam(&mCount, "Count");
}

void HasPouchItemByPouchCategory::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Category");
    loadInt(arg.param_accessor, "Count");
}

BOTW_EXPORT_OVERLOAD(0x02a8f670, void (HasPouchItemByPouchCategory::*)(const evfl::QueryArg&),
                     &HasPouchItemByPouchCategory::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a8f6f8, void (HasPouchItemByPouchCategory::*)(),
                     &HasPouchItemByPouchCategory::loadParams);

} // namespace uking::query
