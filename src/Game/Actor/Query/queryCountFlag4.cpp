// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCountFlag4.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::query {

namespace detail = uking::action::detail;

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

CountFlag4* CountFlag4::construct(CountFlag4* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<CountFlag4*>(detail::allocObject(0x38u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0314b124u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x101992ccu);
    for (s32 off = 0x10; off <= 0x30; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    return self;
}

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

BOTW_EXPORT(0x02a87158, &CountFlag4::construct);
BOTW_EXPORT(0x02a872e8, &CountFlag4::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a874c4, void (CountFlag4::*)(const evfl::QueryArg&),
                     &CountFlag4::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a875ac, void (CountFlag4::*)(), &CountFlag4::loadParams);

} // namespace uking::query
