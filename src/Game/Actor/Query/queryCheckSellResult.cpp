// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckSellResult.h"

#include "botw/abi.h"

namespace uking::query {

s32 CheckSellResult::doQuery() {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(0x02e1a9fcu, 0) == 0)
        return 3;
    switch (botw::abi::call<u32>(0x02e1a9bcu, 0)) {
    case 0u:
        return 0;
    case 13u:
        return 1;
    case 14u:
        return 2;
    default:
        return 3;
    }
#else
    return 3;
#endif
}

BOTW_EXPORT(0x02a7865c, &CheckSellResult::doQuery);

} // namespace uking::query
