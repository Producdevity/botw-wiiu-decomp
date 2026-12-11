// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckDyeShopSelect.h"

#include "prim/seadSafeString.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct GameDataMgrView {
    BOTW_PAD(0x00, 0x710);
    gptr<gptr<void>> mFlagMgrHolder;
    u8 mFlagByte;
};
BOTW_CHECK_OFFSET(GameDataMgrView, mFlagMgrHolder, 0x710);
BOTW_CHECK_OFFSET(GameDataMgrView, mFlagByte, 0x714);
#endif
} // namespace

s32 CheckDyeShopSelect::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr_addr = *botw::guest_to_host<be<u32>>(0x1046d5b0u);
    if (!mgr_addr)
        return 2;
    const auto* mgr = botw::guest_to_host<const GameDataMgrView>(mgr_addr);
    botw::GuestLocal<be<s32>> val(-1);
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1018d554u));
    void* flag_mgr = mgr->mFlagMgrHolder->get();
    if (botw::abi::call<s32>(0x0320fadcu, flag_mgr, val.ptr(), key.ptr(),
                             static_cast<u32>(mgr->mFlagByte), 1u) == 0)
        return 2;
    const u32 v = static_cast<u32>(*val);
    if (v == 9u)
        return 0;
    if (v == 10u)
        return 1;
    return 2;
#else
    return 2;
#endif
}

BOTW_EXPORT(0x02a5475c, &CheckDyeShopSelect::doQuery);

} // namespace uking::query
