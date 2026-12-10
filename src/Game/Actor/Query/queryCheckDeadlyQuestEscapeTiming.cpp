// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckDeadlyQuestEscapeTiming.h"

namespace uking::query {

s32 CheckDeadlyQuestEscapeTiming::doQuery() {
#if BOTW_GUEST_LAYOUT
    return botw::abi::tail_call<s32>(0x02a4fc7cu, 1);
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a50090, &CheckDeadlyQuestEscapeTiming::doQuery);

} // namespace uking::query
