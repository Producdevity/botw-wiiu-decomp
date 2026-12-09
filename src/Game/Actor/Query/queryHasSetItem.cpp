// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasSetItem.h"

namespace uking::query {

void HasSetItem::loadParams() {
    getDynamicParam(&mCount, "Count");
    getDynamicParam(&mItemName, "ItemName");
}

void HasSetItem::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Count");
    loadString(arg.param_accessor, "ItemName");
}

BOTW_EXPORT_OVERLOAD(0x02a90348, void (HasSetItem::*)(const evfl::QueryArg&),
                     &HasSetItem::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a903d0, void (HasSetItem::*)(), &HasSetItem::loadParams);

} // namespace uking::query
