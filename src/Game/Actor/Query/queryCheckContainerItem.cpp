// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckContainerItem.h"

namespace uking::query {

s32 CheckContainerItem::doQuery() {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<bool>(0x033949bcu, &mPorchItemName, 0xf9c66decu))
        return 1;
    if (botw::abi::call<bool>(0x033949bcu, &mPorchItemName, 0xf321a28cu))
        return 1;
    return 0;
#else
    return 0;
#endif
}

void CheckContainerItem::loadParams() { getDynamicParam(&mPorchItemName, "PorchItemName"); }

void CheckContainerItem::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "PorchItemName");
}

BOTW_EXPORT(0x02a4d148, &CheckContainerItem::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a4d1bc, void (CheckContainerItem::*)(const evfl::QueryArg&),
                     &CheckContainerItem::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a4d200, void (CheckContainerItem::*)(), &CheckContainerItem::loadParams);

} // namespace uking::query
