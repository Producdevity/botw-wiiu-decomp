// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryComparePlayerFireResistantLevel.h"

namespace uking::query {

s32 ComparePlayerFireResistantLevel::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x10463f38u);
    if (!mgr)
        return 0;
    if (!botw::abi::call<void*>(0x02d497c4u, botw::guest_to_host<void>(mgr)))
        return 0;
    const u32 mgr2 = *botw::guest_to_host<be<u32>>(0x10463f38u);
    void* player = botw::abi::call<void*>(0x02d497c4u, botw::guest_to_host<void>(mgr2));
    s32 level = botw::abi::call<s32>(0x02d3865cu, player);
    if (level > 4)
        level = 4;
    return level;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a83a64, &ComparePlayerFireResistantLevel::doQuery);

} // namespace uking::query
