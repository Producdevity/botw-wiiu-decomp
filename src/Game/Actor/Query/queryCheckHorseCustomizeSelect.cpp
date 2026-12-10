// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckHorseCustomizeSelect.h"

namespace uking::query {

s32 CheckHorseCustomizeSelect::doQuery() {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(0x02e1a9fcu, 0) == 0)
        return 2;
    const u32 res = botw::abi::call<u32>(0x02e1a9bcu, 0);
    if (res == 0u)
        return 0;
    if (res == 15u)
        return 1;
    return 2;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a63b18, &CheckHorseCustomizeSelect::doQuery);

} // namespace uking::query
