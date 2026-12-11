// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPlayerRideHorse.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct PlayerVtableView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const void> mVtable;
};
BOTW_CHECK_OFFSET(PlayerVtableView, mVtable, 0xe8);
#endif
} // namespace

s32 CheckPlayerRideHorse::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x10463f38u);
    if (!mgr)
        return 0;
    auto* player = botw::abi::call<PlayerVtableView*>(0x02d497c4u, botw::guest_to_host<void>(mgr));
    if (!player)
        return 0;
    const u32 fn = *botw::guest_to_host<be<u32>>(player->mVtable.raw() + 0x58cu);
    return botw::abi::call<s32>(fn, player) != 0 ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a6f640, &CheckPlayerRideHorse::doQuery);

} // namespace uking::query
