// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasPorchItemByCategory.h"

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

s32 countByKey(void* mgr, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<s32>(0x02eb8eb4u, mgr, key.ptr(), 1);
}

s32 countByHash(void* mgr, u32 hash, s32 flag) {
    return botw::abi::call<s32>(0x02eb907cu, mgr, hash, flag);
}

} // namespace

s32 HasPorchItemByCategory::doQuery() {
    void* mgr = rawPtr(botw::global_at<gptr<u8>, 0x10469978u>());
    if (!mgr)
        return 1;

    const u32 category = static_cast<u32>(*rawPtr(mCategory));
    s32 count = 0;
    switch (category) {
    case 0:
        count = countByKey(mgr, 0x1019ad9cu);
        break;
    case 1:
        count = countByKey(mgr, 0x1019ada8u);
        break;
    case 2:
        count = countByKey(mgr, 0x1019ad84u);
        break;
    case 3:
        count = countByKey(mgr, 0x1019adb8u);
        break;
    case 4:
        count = countByHash(mgr, 0x19f6c13au, 0);
        break;
    case 5:
        count = countByKey(mgr, 0x1019adccu);
        break;
    case 6:
        count = countByHash(mgr, 0x7a3964c1u, 1);
        break;
    case 7:
        count = countByHash(mgr, 0x812ee444u, 1);
        break;
    case 8:
        count = countByHash(mgr, 0xb0f85060u, 1);
        break;
    case 9:
        count = countByHash(mgr, 0xbd7fd9d5u, 1);
        break;
    case 10:
        count = countByHash(mgr, 0xbbf08f85u, 1);
        break;
    case 11:
        count = countByHash(mgr, 0xd7c5d3b2u, 1);
        break;
    case 12:
        count = countByHash(mgr, 0xa462bb50u, 1);
        break;
    case 13:
        count = countByHash(mgr, 0xe13449bfu, 1);
        break;
    case 14:
        count = countByKey(mgr, 0x1019ade0u);
        break;
    case 15:
        count = countByKey(mgr, 0x1019ad90u);
        break;
    case 16:
        count = countByHash(mgr, 0x19f6c13au, 1);
        break;
    default:
        break;
    }
    return (count < static_cast<s32>(*rawPtr(mCount))) ? 1 : 0;
}

void HasPorchItemByCategory::loadParams() {
    getDynamicParam(&mCategory, "Category");
    getDynamicParam(&mCount, "Count");
}

void HasPorchItemByCategory::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Category");
    loadInt(arg.param_accessor, "Count");
}

BOTW_EXPORT(0x02a8e55c, &HasPorchItemByCategory::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a8e918, void (HasPorchItemByCategory::*)(const evfl::QueryArg&),
                     &HasPorchItemByCategory::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a8e9a0, void (HasPorchItemByCategory::*)(),
                     &HasPorchItemByCategory::loadParams);

} // namespace uking::query
