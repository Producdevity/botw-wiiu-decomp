// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasPorchItemByCategory.h"

namespace uking::query {

void HasPorchItemByCategory::loadParams() {
    getDynamicParam(&mCategory, "Category");
    getDynamicParam(&mCount, "Count");
}

void HasPorchItemByCategory::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Category");
    loadInt(arg.param_accessor, "Count");
}

BOTW_EXPORT_OVERLOAD(0x02a8e918, void (HasPorchItemByCategory::*)(const evfl::QueryArg&),
                     &HasPorchItemByCategory::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a8e9a0, void (HasPorchItemByCategory::*)(),
                     &HasPorchItemByCategory::loadParams);

} // namespace uking::query
