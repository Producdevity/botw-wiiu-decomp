// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckBalladOfHeroActiveTiming.h"

namespace uking::query {

s32 CheckBalladOfHeroActiveTiming::doQuery() {
#if BOTW_GUEST_LAYOUT
    return botw::abi::tail_call<s32>(0x02a4c734u, this);
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a4c8d8, &CheckBalladOfHeroActiveTiming::doQuery);

} // namespace uking::query
