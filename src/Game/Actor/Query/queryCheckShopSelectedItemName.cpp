// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckShopSelectedItemName.h"

namespace uking::query {

s32 CheckShopSelectedItemName::doQuery() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<gptr<const char>> selected_name(botw::guest_to_host<const char>(0x10263a00u));
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10195a10u));
    botw::abi::call<void>(0x02e1d5fcu, selected_name.ptr(), key.ptr(), 0);

    botw::GuestLocal<sead::SafeString> selected_str(selected_name->get());
    mPorchItemName.callAssureTermination();
    mPorchItemName.callAssureTermination();
    selected_str->callAssureTermination();
    const char* lhs = mPorchItemName.cstr();
    const char* rhs = selected_str->cstr();
    if (lhs == rhs)
        return 1;
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    for (u32 i = 0; i <= 0x80000u; ++i) {
        const u8 a = static_cast<u8>(lhs[i]);
        const u8 b = static_cast<u8>(rhs[i]);
        if (a != b)
            return 0;
        if (a == nul)
            return 1;
    }
    return 0;
#else
    return 0;
#endif
}

void CheckShopSelectedItemName::loadParams() { getDynamicParam(&mPorchItemName, "PorchItemName"); }

void CheckShopSelectedItemName::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "PorchItemName");
}

BOTW_EXPORT(0x02a791d4, &CheckShopSelectedItemName::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a792e0, void (CheckShopSelectedItemName::*)(const evfl::QueryArg&),
                     &CheckShopSelectedItemName::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a79324, void (CheckShopSelectedItemName::*)(),
                     &CheckShopSelectedItemName::loadParams);

} // namespace uking::query
