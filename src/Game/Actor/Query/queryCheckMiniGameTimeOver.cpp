// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckMiniGameTimeOver.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct MiniGameMgrView {
    BOTW_PAD(0x00, 0x14);
    be<u32> mState;
};
BOTW_CHECK_OFFSET(MiniGameMgrView, mState, 0x14);
#endif
} // namespace

s32 CheckMiniGameTimeOver::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr_addr = *botw::guest_to_host<be<u32>>(0x1046d6c8u);
    if (!mgr_addr)
        return 0;
    const auto* mgr = botw::guest_to_host<const MiniGameMgrView>(mgr_addr);
    return static_cast<u32>(mgr->mState) == 2u ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a694bc, &CheckMiniGameTimeOver::doQuery);

} // namespace uking::query
