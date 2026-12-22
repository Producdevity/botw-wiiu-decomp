// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCompareGameDataTime.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::query {

namespace detail = uking::action::detail;

namespace {
#if BOTW_GUEST_LAYOUT
struct GameDataMgrIntView {
    BOTW_PAD(0x000, 0x700);
    gptr<gptr<void>> mIntFlagMgrHolder;
    u8 mFlagByte;
};
BOTW_CHECK_OFFSET(GameDataMgrIntView, mIntFlagMgrHolder, 0x700);
BOTW_CHECK_OFFSET(GameDataMgrIntView, mFlagByte, 0x704);
#endif
} // namespace

CompareGameDataTime* CompareGameDataTime::construct(CompareGameDataTime* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<CompareGameDataTime*>(detail::allocObject(0x40u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kQueryCtor, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1019813cu);
    for (s32 off = 0x10; off < 0x40; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    return self;
}

s32 CompareGameDataTime::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr_addr = *botw::guest_to_host<be<u32>>(0x1046d5b0u);
    if (!mgr_addr)
        return 0;

    const auto* mgr = botw::guest_to_host<const GameDataMgrIntView>(mgr_addr);
    auto get_int = [mgr](be<s32>* out, const sead::SafeString* key) -> bool {
        return botw::abi::call<s32>(0x0320fadcu, mgr->mIntFlagMgrHolder->get(), out, key,
                                    static_cast<u32>(mgr->mFlagByte), 1u) != 0;
    };

    botw::GuestLocal<be<s32>> min_a(0);
    botw::GuestLocal<be<s32>> sec_a(0);
    botw::GuestLocal<be<s32>> milli_a(0);
    botw::GuestLocal<be<s32>> min_b(0);
    botw::GuestLocal<be<s32>> sec_b(0);
    botw::GuestLocal<be<s32>> milli_b(0);

    if (!get_int(min_a.ptr(), &mGameDataIntMinA) || !get_int(sec_a.ptr(), &mGameDataIntSecA) ||
        !get_int(milli_a.ptr(), &mGameDataIntMilliA) || !get_int(min_b.ptr(), &mGameDataIntMinB) ||
        !get_int(sec_b.ptr(), &mGameDataIntSecB) || !get_int(milli_b.ptr(), &mGameDataIntMilliB)) {
        return 0;
    }

    const s32 total_a = static_cast<s32>(*min_a) * 60000 + static_cast<s32>(*sec_a) * 1000 +
                        static_cast<s32>(*milli_a);
    const s32 total_b = static_cast<s32>(*min_b) * 60000 + static_cast<s32>(*sec_b) * 1000 +
                        static_cast<s32>(*milli_b);
    if (total_a < total_b)
        return 0;
    return total_a == total_b ? 1 : 2;
#else
    return 0;
#endif
}

void CompareGameDataTime::loadParams() {
    getDynamicParam(&mGameDataIntMinA, "GameDataIntMinA");
    getDynamicParam(&mGameDataIntSecA, "GameDataIntSecA");
    getDynamicParam(&mGameDataIntMilliA, "GameDataIntMilliA");
    getDynamicParam(&mGameDataIntMinB, "GameDataIntMinB");
    getDynamicParam(&mGameDataIntSecB, "GameDataIntSecB");
    getDynamicParam(&mGameDataIntMilliB, "GameDataIntMilliB");
}

void CompareGameDataTime::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "GameDataIntMinA");
    loadString(arg.param_accessor, "GameDataIntSecA");
    loadString(arg.param_accessor, "GameDataIntMilliA");
    loadString(arg.param_accessor, "GameDataIntMinB");
    loadString(arg.param_accessor, "GameDataIntSecB");
    loadString(arg.param_accessor, "GameDataIntMilliB");
}

BOTW_EXPORT(0x02a82d18, &CompareGameDataTime::construct);
BOTW_EXPORT(0x02a82ec8, &CompareGameDataTime::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a83068, void (CompareGameDataTime::*)(const evfl::QueryArg&),
                     &CompareGameDataTime::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a83170, void (CompareGameDataTime::*)(), &CompareGameDataTime::loadParams);

} // namespace uking::query
