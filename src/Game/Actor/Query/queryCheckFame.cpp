// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckFame.h"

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

s32 CheckFame::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr_addr = *botw::guest_to_host<be<u32>>(0x1046d5b0u);
    if (!mgr_addr)
        return 0;
    const auto* mgr = botw::guest_to_host<const GameDataMgrView>(mgr_addr);
    botw::GuestLocal<be<s32>> val(0);
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1018f690u));
    void* flag_mgr = mgr->mFlagMgrHolder->get();
    if (botw::abi::call<s32>(0x0320fadcu, flag_mgr, val.ptr(), key.ptr(),
                             static_cast<u32>(mgr->mFlagByte), 1u) != 1)
        return 0;
    return static_cast<s32>(*val) >= static_cast<s32>(*mValue) ? 1 : 0;
#else
    return 0;
#endif
}

void CheckFame::loadParams() { getDynamicParam(&mValue, "Value"); }

void CheckFame::loadParams(const evfl::QueryArg& arg) { loadInt(arg.param_accessor, "Value"); }

BOTW_EXPORT(0x02a5dcbc, &CheckFame::doQuery);

BOTW_EXPORT_OVERLOAD(0x02a5dd68, void (CheckFame::*)(const evfl::QueryArg&),
                     &CheckFame::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5ddac, void (CheckFame::*)(), &CheckFame::loadParams);

} // namespace uking::query
