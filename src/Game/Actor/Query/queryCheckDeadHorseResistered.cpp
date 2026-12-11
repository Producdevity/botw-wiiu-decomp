// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckDeadHorseResistered.h"

namespace uking::query {

s32 CheckDeadHorseResistered::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x1046d780u);
    if (!mgr)
        return 0;
    const s32 count = botw::abi::call<s32>(0x0330e9c0u, botw::guest_to_host<void>(mgr));
    return count > 0 ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a4fb40, &CheckDeadHorseResistered::doQuery);

} // namespace uking::query
