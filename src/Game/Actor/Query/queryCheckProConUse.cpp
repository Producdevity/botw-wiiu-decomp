// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckProConUse.h"

namespace uking::query {

s32 CheckProConUse::doQuery() {
#if BOTW_GUEST_LAYOUT
    void* ctrl = *botw::guest_to_host<gptr<void>>(0x1046d2dcu);
    return botw::abi::call<s32>(0x031a9588u, ctrl) == 2 ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a7426c, &CheckProConUse::doQuery);

} // namespace uking::query
