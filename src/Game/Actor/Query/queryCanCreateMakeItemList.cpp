// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCanCreateMakeItemList.h"

namespace uking::query {

s32 CanCreateMakeItemList::doQuery() {
#if BOTW_GUEST_LAYOUT
    u32 comp = *botw::guest_to_host<be<u32>>(mActor.raw() + 0x39Cu);
    u32 mgr = *botw::guest_to_host<be<u32>>(comp + 0xB0u);
    u32 shop_type = static_cast<u32>(*mShopType);
    u32 shop_str = *botw::guest_to_host<be<u32>>(0x10463838u + (shop_type << 2));
    botw::GuestLocal<sead::SafeString> shop_name(sead::SafeString::fromGuestAddr(shop_str));
    u32 main_mat = *reinterpret_cast<const u8*>(mIncludePorchMainMat.get());
    u32 sub_mat = *reinterpret_cast<const u8*>(mIncludePorchSubMat.get());
    return botw::abi::call<s32>(0x02e4d120u, botw::guest_to_host<void>(mgr), shop_name.ptr(),
                                main_mat, sub_mat);
#else
    return 0;
#endif
}

void CanCreateMakeItemList::loadParams() {
    getDynamicParam(&mShopType, "ShopType");
    getDynamicParam(&mIncludePorchMainMat, "IncludePorchMainMat");
    getDynamicParam(&mIncludePorchSubMat, "IncludePorchSubMat");
}

void CanCreateMakeItemList::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "ShopType");
    loadBool(arg.param_accessor, "IncludePorchMainMat");
    loadBool(arg.param_accessor, "IncludePorchSubMat");
}

BOTW_EXPORT(0x02a429e8, &CanCreateMakeItemList::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a42a50, void (CanCreateMakeItemList::*)(const evfl::QueryArg&),
                     &CanCreateMakeItemList::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a42af8, void (CanCreateMakeItemList::*)(),
                     &CanCreateMakeItemList::loadParams);

} // namespace uking::query
