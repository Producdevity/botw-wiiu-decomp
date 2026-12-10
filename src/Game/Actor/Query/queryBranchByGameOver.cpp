// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryBranchByGameOver.h"

namespace uking::query {

s32 BranchByGameOver::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 reason = botw::abi::call<u32>(0x0307417cu);
    if (reason > 6u)
        return 0;
    return reason == 6u ? 2 : 1;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a41ec4, &BranchByGameOver::doQuery);

} // namespace uking::query
