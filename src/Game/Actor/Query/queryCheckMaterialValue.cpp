// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckMaterialValue.h"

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

s32 CheckMaterialValue::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr_addr = *botw::guest_to_host<be<u32>>(0x1046d5b0u);
    botw::GuestLocal<be<s32>> val(0);
    if (!mgr_addr)
        return 0;
    const auto* mgr = botw::guest_to_host<const GameDataMgrView>(mgr_addr);
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10191b84u));
    void* flag_mgr = mgr->mFlagMgrHolder->get();
    botw::abi::call<void>(0x0320fadcu, flag_mgr, val.ptr(), key.ptr(),
                          static_cast<u32>(mgr->mFlagByte), 1u);
    return static_cast<s32>(*val) > 0 ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a685e4, &CheckMaterialValue::doQuery);

} // namespace uking::query
