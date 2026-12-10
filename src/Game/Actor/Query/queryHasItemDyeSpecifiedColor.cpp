// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryHasItemDyeSpecifiedColor.h"

namespace uking::query {

s32 HasItemDyeSpecifiedColor::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 ret = botw::abi::call<u32>(0x02e1aa3cu, 0);
    return (ret == 0u || ret == 9u) ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a8c740, &HasItemDyeSpecifiedColor::doQuery);

} // namespace uking::query
