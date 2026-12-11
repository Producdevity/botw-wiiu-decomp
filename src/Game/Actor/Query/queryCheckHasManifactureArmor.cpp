// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckHasManifactureArmor.h"

namespace uking::query {

s32 CheckHasManifactureArmor::doQuery() {
#if BOTW_GUEST_LAYOUT
    const s32 rank = botw::abi::call<s32>(0x02e18d04u, 0);
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x10469978u);
    if (!mgr)
        return 0;
    return botw::abi::call<s32>(0x02ebc4d0u, botw::guest_to_host<void>(mgr), rank + 1) != 0 ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a63000, &CheckHasManifactureArmor::doQuery);

} // namespace uking::query
