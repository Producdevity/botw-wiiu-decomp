// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasItemDye.h"

namespace uking::query {

s32 HasItemDye::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x10469978u);
    if (!mgr)
        return 0;
    return botw::abi::call<s32>(0x02ebf0fcu, botw::guest_to_host<void>(mgr)) != 0 ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a8c3f8, &HasItemDye::doQuery);

} // namespace uking::query
