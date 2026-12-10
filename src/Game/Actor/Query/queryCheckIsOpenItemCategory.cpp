// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckIsOpenItemCategory.h"

namespace uking::query {

s32 CheckIsOpenItemCategory::doQuery() {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(botw::abi::call<u32>(0x02e19494u, static_cast<s32>(*mCategory), 0) ^
                            1u);
#else
    return 0;
#endif
}

void CheckIsOpenItemCategory::loadParams() { getDynamicParam(&mCategory, "Category"); }

void CheckIsOpenItemCategory::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Category");
}

BOTW_EXPORT(0x02a6437c, &CheckIsOpenItemCategory::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a643ac, void (CheckIsOpenItemCategory::*)(const evfl::QueryArg&),
                     &CheckIsOpenItemCategory::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a643f0, void (CheckIsOpenItemCategory::*)(),
                     &CheckIsOpenItemCategory::loadParams);

} // namespace uking::query
