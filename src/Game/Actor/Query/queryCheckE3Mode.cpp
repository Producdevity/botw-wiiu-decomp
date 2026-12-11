// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckE3Mode.h"

namespace uking::query {

s32 CheckE3Mode::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x10464064u);
    if (!mgr)
        return 0;
    void* e3 = botw::guest_to_host<void>(mgr);
    if (botw::abi::call<s32>(0x02dbef3cu, e3) != 0)
        return 1;
    if (botw::abi::call<s32>(0x02dbef9cu, e3) != 0)
        return 2;
    if (botw::abi::call<s32>(0x02dbeffcu, e3) != 0)
        return 3;
    return 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a552cc, &CheckE3Mode::doQuery);

} // namespace uking::query
