// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCountFlag4.h"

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

s32 CountFlag4::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto mgr = *botw::guest_to_host<const gptr<GameDataMgrView>>(0x1046d5b0u);
    if (!mgr)
        return 0;
    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    botw::GuestLocal<u8> val;
    *val = 0u;
    s32 count = 0;
    sead::SafeString* flags[5] = {
        &mGameDataFlagNo0, &mGameDataFlagNo1, &mGameDataFlagNo2,
        &mGameDataFlagNo3, &mGameDataFlagNo4,
    };
    for (sead::SafeString* flag : flags) {
        const auto top = *reinterpret_cast<const gptr<const u8>*>(flag);
        if (*static_cast<const u8*>(top) == nul)
            continue;
        auto* flag_mgr = static_cast<void*>(*mgr->mFlagMgr);
        if (botw::abi::call<s32>(0x0320fa14u, flag_mgr, val.ptr(), flag,
                                 static_cast<u32>(mgr->mFlag704), 1u) != 0 &&
            *val != 0u) {
            ++count;
        }
    }
    return count;
#else
    return 0;
#endif
}

void CountFlag4::loadParams() {
    getDynamicParam(&mGameDataFlagNo0, "GameDataFlagNo0");
    getDynamicParam(&mGameDataFlagNo1, "GameDataFlagNo1");
    getDynamicParam(&mGameDataFlagNo2, "GameDataFlagNo2");
    getDynamicParam(&mGameDataFlagNo3, "GameDataFlagNo3");
    getDynamicParam(&mGameDataFlagNo4, "GameDataFlagNo4");
}

void CountFlag4::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "GameDataFlagNo0");
    loadString(arg.param_accessor, "GameDataFlagNo1");
    loadString(arg.param_accessor, "GameDataFlagNo2");
    loadString(arg.param_accessor, "GameDataFlagNo3");
    loadString(arg.param_accessor, "GameDataFlagNo4");
}

BOTW_EXPORT(0x02a872e8, &CountFlag4::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a874c4, void (CountFlag4::*)(const evfl::QueryArg&),
                     &CountFlag4::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a875ac, void (CountFlag4::*)(), &CountFlag4::loadParams);

} // namespace uking::query
