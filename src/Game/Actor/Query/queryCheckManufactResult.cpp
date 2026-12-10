// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckManufactResult.h"

namespace uking::query {

s32 CheckManufactResult::doQuery() {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(0x02e1a9fcu, 0) == 0)
        return 6;
    const u32 res = botw::abi::call<u32>(0x02e1a9bcu, 0);
    if (res == 0u)
        return 0;
    if (res == 2u)
        return 4;
    if (res >= 4u && res <= 7u) {
        static constexpr u8 kMap[4] = {1, 2, 3, 5};
        return kMap[res - 4u];
    }
    return 6;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a66524, &CheckManufactResult::doQuery);

} // namespace uking::query
