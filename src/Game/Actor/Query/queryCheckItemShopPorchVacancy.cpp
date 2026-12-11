// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckItemShopPorchVacancy.h"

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

s32 CheckItemShopPorchVacancy::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr_addr = *botw::guest_to_host<be<u32>>(0x1046d5b0u);
    if (!mgr_addr)
        return 1;
    const auto* mgr = botw::guest_to_host<const GameDataMgrView>(mgr_addr);
    botw::GuestLocal<be<s32>> val(-1);
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10190fa8u));
    void* flag_mgr = mgr->mFlagMgrHolder->get();
    if (botw::abi::call<s32>(0x0320fadcu, flag_mgr, val.ptr(), key.ptr(),
                             static_cast<u32>(mgr->mFlagByte), 1u) == 0)
        return 1;
    return static_cast<s32>(*val) == 7 ? 0 : 1;
#else
    return 1;
#endif
}

BOTW_EXPORT(0x02a64dc4, &CheckItemShopPorchVacancy::doQuery);

} // namespace uking::query
