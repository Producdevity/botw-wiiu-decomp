// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckDieCnt.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct FixedString64View {
    gptr<char> mStringTop;
    be<u32> mVtable;
    be<s32> mBufferSize;
    char mBuffer[64];
};
BOTW_CHECK_OFFSET(FixedString64View, mVtable, 0x04);
BOTW_CHECK_OFFSET(FixedString64View, mBufferSize, 0x08);
BOTW_CHECK_OFFSET(FixedString64View, mBuffer, 0x0c);

struct GameDataMgrView {
    BOTW_PAD(0x00, 0x700);
    gptr<gptr<void>> mFlagMgr;
    u8 mFlag704;
};
BOTW_CHECK_OFFSET(GameDataMgrView, mFlagMgr, 0x700);
BOTW_CHECK_OFFSET(GameDataMgrView, mFlag704, 0x704);
#endif
} // namespace

s32 CheckDieCnt::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto mgr = *botw::guest_to_host<const gptr<GameDataMgrView>>(0x1046d5b0u);
    if (!mgr)
        return 0;
    botw::GuestLocal<FixedString64View> flag_name;
    flag_name->mStringTop = flag_name->mBuffer;
    flag_name->mBufferSize = 64;
    flag_name->mVtable = 0x10263950u;
    botw::abi::call<void>(0x030b0fbcu, flag_name.ptr());
    flag_name->mStringTop[0] = *botw::guest_to_host<const char>(0x10263a00u);
    flag_name->mVtable = 0x1018c620u;

    const auto actor_name_vtbl = *reinterpret_cast<const gptr<const be<u32>>*>(
        reinterpret_cast<const u8*>(&mActorName) + 0x04);
    const u32 term_fn = static_cast<u32>(actor_name_vtbl[7]);
    botw::abi::call<void>(term_fn, &mActorName);

    const auto* fmt = botw::guest_to_host<const char>(0x1018c844u);
    const auto actor_cstr = *reinterpret_cast<const gptr<const char>*>(&mActorName);
    botw::abi::call<void>(0x030b0e10u, flag_name.ptr(), fmt, static_cast<const char*>(actor_cstr));

    botw::GuestLocal<be<s32>> count;
    *count = 0;
    auto* flag_mgr = static_cast<void*>(*mgr->mFlagMgr);
    if (botw::abi::call<s32>(0x0320fadcu, flag_mgr, count.ptr(), flag_name.ptr(),
                             static_cast<u32>(mgr->mFlag704), 1u) == 0) {
        return 0;
    }
    return static_cast<s32>(*count) > static_cast<s32>(*mCount) ? 1 : 0;
#else
    return 0;
#endif
}

void CheckDieCnt::loadParams() {
    getDynamicParam(&mCount, "Count");
    getDynamicParam(&mActorName, "ActorName");
}

void CheckDieCnt::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Count");
    loadString(arg.param_accessor, "ActorName");
}

BOTW_EXPORT(0x02a50ba4, &CheckDieCnt::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a50cb0, void (CheckDieCnt::*)(const evfl::QueryArg&),
                     &CheckDieCnt::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a50d38, void (CheckDieCnt::*)(), &CheckDieCnt::loadParams);

} // namespace uking::query
