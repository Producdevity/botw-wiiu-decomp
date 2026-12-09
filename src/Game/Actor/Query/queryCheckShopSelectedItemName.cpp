// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckShopSelectedItemName.h"

namespace uking::query {

void CheckShopSelectedItemName::loadParams() { getDynamicParam(&mPorchItemName, "PorchItemName"); }

void CheckShopSelectedItemName::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "PorchItemName");
}

BOTW_EXPORT_OVERLOAD(0x02a792e0, void (CheckShopSelectedItemName::*)(const evfl::QueryArg&),
                     &CheckShopSelectedItemName::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a79324, void (CheckShopSelectedItemName::*)(),
                     &CheckShopSelectedItemName::loadParams);

} // namespace uking::query
