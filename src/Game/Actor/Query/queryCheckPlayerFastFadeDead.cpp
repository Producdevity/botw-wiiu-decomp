// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPlayerFastFadeDead.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct PlayerFlagsView {
    BOTW_PAD(0x00, 0x840);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(PlayerFlagsView, mFlags, 0x840);
#endif
} // namespace

s32 CheckPlayerFastFadeDead::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x10463f38u);
    if (!mgr)
        return 0;
    const auto* player =
        botw::abi::call<const PlayerFlagsView*>(0x02d497c4u, botw::guest_to_host<void>(mgr));
    if (!player)
        return 0;
    return (static_cast<u32>(player->mFlags) & 0x40000000u) != 0u ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a6d404, &CheckPlayerFastFadeDead::doQuery);

} // namespace uking::query
