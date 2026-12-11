// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckFlag.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct GameDataMgrView {
    BOTW_PAD(0x00, 0x700);
    gptr<gptr<void>> mFlagMgr;
    u8 mFlag704;
};
BOTW_CHECK_OFFSET(GameDataMgrView, mFlagMgr, 0x700);
BOTW_CHECK_OFFSET(GameDataMgrView, mFlag704, 0x704);
#endif
} // namespace

s32 CheckFlag::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto mgr = *botw::guest_to_host<const gptr<GameDataMgrView>>(0x1046d5b0u);
    botw::GuestLocal<u8> value;
    *value = 0u;
    auto* flag_mgr = static_cast<void*>(*mgr->mFlagMgr);
    botw::abi::call<void>(0x0320fa14u, flag_mgr, value.ptr(), &mFlagName,
                          static_cast<u32>(mgr->mFlag704), 1u);
    return static_cast<s32>(*value);
#else
    return 0;
#endif
}

void CheckFlag::loadParams() { getDynamicParam(&mFlagName, "FlagName"); }

void CheckFlag::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "FlagName");
}

BOTW_EXPORT(0x02a5e61c, &CheckFlag::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a5e668, void (CheckFlag::*)(const evfl::QueryArg&),
                     &CheckFlag::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a5e6ac, void (CheckFlag::*)(), &CheckFlag::loadParams);

} // namespace uking::query
