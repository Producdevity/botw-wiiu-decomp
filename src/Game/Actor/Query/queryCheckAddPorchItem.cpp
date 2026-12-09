// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckAddPorchItem.h"

namespace uking::query {

s32 CheckAddPorchItem::doQuery() {
#if BOTW_GUEST_LAYOUT
    return botw::abi::tail_call<s32>(0x0307cd30u, &mPorchItemName, static_cast<s32>(*mCount));
#else
    return 0;
#endif
}

void CheckAddPorchItem::loadParams() {
    getDynamicParam(&mCount, "Count");
    getDynamicParam(&mPorchItemName, "PorchItemName");
}

void CheckAddPorchItem::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Count");
    loadString(arg.param_accessor, "PorchItemName");
}

BOTW_EXPORT(0x02a4a858, &CheckAddPorchItem::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a4a868, void (CheckAddPorchItem::*)(const evfl::QueryArg&),
                     &CheckAddPorchItem::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a4a8f0, void (CheckAddPorchItem::*)(), &CheckAddPorchItem::loadParams);

} // namespace uking::query
