// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsEquippedWithLowerBody.h"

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

s32 IsEquippedWithLowerBody::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x10463f38u);
    if (!mgr)
        return 1;
    const auto* player =
        botw::abi::call<const PlayerFlagsView*>(0x02d497c4u, botw::guest_to_host<void>(mgr));
    if (!player)
        return 1;
    return (static_cast<u32>(player->mFlags) & 0x80u) != 0u ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a97a6c, &IsEquippedWithLowerBody::doQuery);

} // namespace uking::query
