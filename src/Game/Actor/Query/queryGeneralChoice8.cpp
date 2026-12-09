// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryGeneralChoice8.h"

namespace uking::query {

s32 GeneralChoice8::doQuery() {
#if BOTW_GUEST_LAYOUT
    u32 name = botw::abi::call<u32>(0x0314b7b0u, this);
    s32 idx = botw::abi::call<s32>(0x0339c6c4u, 8, botw::guest_to_host<void>(name));
    return idx < 0 ? 0 : idx;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a89460, &GeneralChoice8::doQuery);

} // namespace uking::query
