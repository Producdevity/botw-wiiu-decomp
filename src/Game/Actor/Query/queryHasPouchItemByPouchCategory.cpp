// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasPouchItemByPouchCategory.h"

#include "botw/globals.h"
#include "prim/seadSafeString.h"

namespace uking::query {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const botw::gptr<T>& ptr) noexcept {
    return static_cast<T*>(ptr);
}
#endif

} // namespace

s32 HasPouchItemByPouchCategory::doQuery() {
    void* mgr = rawPtr(botw::global_at<gptr<u8>, 0x10469978u>());
    if (!mgr)
        return 1;

    const u32 category = static_cast<u32>(*rawPtr(mCategory));
    s32 count = 0;
    switch (category) {
    case 0:
        count = botw::abi::call<s32>(0x02eb9410u, mgr, 0);
        break;
    case 1: {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1019b08cu));
        count = botw::abi::call<s32>(0x02eb8eb4u, mgr, key.ptr(), 0);
        break;
    }
    case 2:
        count = botw::abi::call<s32>(0x02eb907cu, mgr, 0x19f6c13au, 0);
        break;
    case 3:
        count = botw::abi::call<s32>(0x02eb9410u, mgr, 2);
        break;
    case 4:
        count = botw::abi::call<s32>(0x02eb9410u, mgr, 3);
        break;
    case 5:
        count = botw::abi::call<s32>(0x02eb9410u, mgr, 4);
        break;
    case 6:
        count = botw::abi::call<s32>(0x02eb9410u, mgr, 5);
        break;
    case 7:
        count = botw::abi::call<s32>(0x02eb9410u, mgr, 6);
        break;
    default:
        break;
    }
    return (count < static_cast<s32>(*rawPtr(mCount))) ? 1 : 0;
}

void HasPouchItemByPouchCategory::loadParams() {
    getDynamicParam(&mCategory, "Category");
    getDynamicParam(&mCount, "Count");
}

void HasPouchItemByPouchCategory::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Category");
    loadInt(arg.param_accessor, "Count");
}

BOTW_EXPORT(0x02a8f4d0, &HasPouchItemByPouchCategory::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a8f670, void (HasPouchItemByPouchCategory::*)(const evfl::QueryArg&),
                     &HasPouchItemByPouchCategory::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a8f6f8, void (HasPouchItemByPouchCategory::*)(),
                     &HasPouchItemByPouchCategory::loadParams);

} // namespace uking::query
