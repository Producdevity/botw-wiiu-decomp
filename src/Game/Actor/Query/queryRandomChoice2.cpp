// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryRandomChoice2.h"

namespace uking::query {

s32 RandomChoice2::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 rng = *botw::guest_to_host<be<u32>>(0x1046c948u);
    const u32 val = botw::abi::call<u32>(0x030c499cu, botw::guest_to_host<void>(rng));
    return static_cast<s32>(val >> 31);
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02aa5454, &RandomChoice2::doQuery);

} // namespace uking::query
