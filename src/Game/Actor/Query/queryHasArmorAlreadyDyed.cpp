// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasArmorAlreadyDyed.h"

namespace uking::query {

s32 HasArmorAlreadyDyed::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x10469978u);
    s32 count = 0;
    if (mgr != 0u)
        count = botw::abi::call<s32>(0x02ebc418u, botw::guest_to_host<void>(mgr));
    return count > 0 ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a89cd4, &HasArmorAlreadyDyed::doQuery);

} // namespace uking::query
