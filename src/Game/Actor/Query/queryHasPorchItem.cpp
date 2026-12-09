// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasPorchItem.h"

namespace uking::query {

void HasPorchItem::loadParams() {
    getDynamicParam(&mCount, "Count");
    getDynamicParam(&mPorchItemName, "PorchItemName");
}

void HasPorchItem::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Count");
    loadString(arg.param_accessor, "PorchItemName");
}

BOTW_EXPORT_OVERLOAD(0x02a8dc54, void (HasPorchItem::*)(const evfl::QueryArg&),
                     &HasPorchItem::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a8dcdc, void (HasPorchItem::*)(), &HasPorchItem::loadParams);

} // namespace uking::query
