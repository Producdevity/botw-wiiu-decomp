// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPlacedItemSaled.h"

#include "prim/seadSafeString.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct GameDataMgrView {
    BOTW_PAD(0x00, 0x700);
    gptr<gptr<void>> mFlagMgrHolder;
    u8 mFlagByte;
};
BOTW_CHECK_OFFSET(GameDataMgrView, mFlagMgrHolder, 0x700);
BOTW_CHECK_OFFSET(GameDataMgrView, mFlagByte, 0x704);
#endif
} // namespace

s32 CheckPlacedItemSaled::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr_addr = *botw::guest_to_host<be<u32>>(0x1046d5b0u);
    botw::GuestLocal<be<s32>> result(2);
    if (!mgr_addr)
        return 2;
    const auto* mgr = botw::guest_to_host<const GameDataMgrView>(mgr_addr);
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101927f8u));
    void* flag_mgr = mgr->mFlagMgrHolder->get();
    botw::abi::call<void>(0x0320fadcu, flag_mgr, result.ptr(), key.ptr(),
                          static_cast<u32>(mgr->mFlagByte), 1u);
    const s32 val = static_cast<s32>(*result);
    if (val == 3)
        return 1;
    return val;
#else
    return 2;
#endif
}

BOTW_EXPORT(0x02a6ba74, &CheckPlacedItemSaled::doQuery);

} // namespace uking::query
