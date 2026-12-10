// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPorchInItem.h"

namespace uking::query {

s32 CheckPorchInItem::doQuery() {
#if BOTW_GUEST_LAYOUT
    return botw::abi::tail_call<s32>(0x033949bcu, &mPorchItemName, 0xe0194f30u);
#else
    return 0;
#endif
}

void CheckPorchInItem::loadParams() { getDynamicParam(&mPorchItemName, "PorchItemName"); }

void CheckPorchInItem::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "PorchItemName");
}

BOTW_EXPORT(0x02a739a4, &CheckPorchInItem::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a739b4, void (CheckPorchInItem::*)(const evfl::QueryArg&),
                     &CheckPorchInItem::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a739f8, void (CheckPorchInItem::*)(), &CheckPorchInItem::loadParams);

} // namespace uking::query
