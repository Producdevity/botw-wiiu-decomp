// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckPlayerDeadCause.h"

#include "botw/abi.h"

namespace uking::query {

s32 CheckPlayerDeadCause::doQuery() {
#if BOTW_GUEST_LAYOUT
    void* mgr = *botw::guest_to_host<gptr<void>>(0x10463f38u);
    const u32 player = botw::abi::call<u32>(0x02d497c4u, mgr);
    if (player == 0u)
        return 0;

    const u32 raw = botw::abi::call<u32>(0x02b72c30u, player);
    const u32 lo = raw & 0xFFFFu;
    const u32 hi = raw >> 16;

    s32 result = 0;
    if (lo >= 1u && lo <= 9u) {
        result = static_cast<s32>(*botw::guest_to_host<u8>(0x10192a7bu + lo));
    } else if (lo == 11u) {
        result = 13;
    }

    if (hi == 2u) {
        result = (lo == 7u) ? 6 : 9;
    } else if (hi == 4u) {
        result = 10;
    }

    if (lo == 10u) {
        result = 11;
    } else if (lo == 12u) {
        result = 12;
    }
    return result;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a6bc18, &CheckPlayerDeadCause::doQuery);

} // namespace uking::query
