// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckLastDamageAttacker.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct SafeStringRaw {
    gptr<const u8> mStringTop;
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);

struct PlayerAttackerView {
    BOTW_PAD(0x00, 0x974);
    SafeStringRaw mLastAttackerName;
};
BOTW_CHECK_OFFSET(PlayerAttackerView, mLastAttackerName, 0x974);
#endif
} // namespace

s32 CheckLastDamageAttacker::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* mgr = static_cast<void*>(*botw::guest_to_host<const gptr<void>>(0x10463f38u));
    auto* player = botw::abi::call<PlayerAttackerView*>(0x02d497c4u, mgr);
    if (!player)
        return 1;
    const u32 term_p1 = static_cast<u32>(player->mLastAttackerName.mVtable[7]);
    botw::abi::call<void>(term_p1, &player->mLastAttackerName);
    const u32 term_p2 = static_cast<u32>(player->mLastAttackerName.mVtable[7]);
    botw::abi::call<void>(term_p2, &player->mLastAttackerName);

    auto* name_raw = reinterpret_cast<SafeStringRaw*>(&mName);
    const u32 term_n = static_cast<u32>(name_raw->mVtable[7]);
    const auto lhs_ptr = player->mLastAttackerName.mStringTop;
    botw::abi::call<void>(term_n, name_raw);

    const auto rhs_ptr = name_raw->mStringTop;
    if (lhs_ptr.raw() == rhs_ptr.raw())
        return 0;

    const u8* lhs = static_cast<const u8*>(player->mLastAttackerName.mStringTop);
    const u8* rhs = static_cast<const u8*>(rhs_ptr);
    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c1 = lhs[i];
        const u8 c2 = rhs[i];
        if (c1 != c2)
            return 1;
        if (c1 == nul)
            return 0;
    }
    return 1;
#else
    return 0;
#endif
}

void CheckLastDamageAttacker::loadParams() { getDynamicParam(&mName, "Name"); }

void CheckLastDamageAttacker::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "Name");
}

BOTW_EXPORT(0x02a658d8, &CheckLastDamageAttacker::doQuery);
BOTW_EXPORT_OVERLOAD(0x02a659d8, void (CheckLastDamageAttacker::*)(const evfl::QueryArg&),
                     &CheckLastDamageAttacker::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a65a1c, void (CheckLastDamageAttacker::*)(),
                     &CheckLastDamageAttacker::loadParams);

} // namespace uking::query
