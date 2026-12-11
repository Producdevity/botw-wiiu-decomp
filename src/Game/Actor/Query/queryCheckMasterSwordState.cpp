// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckMasterSwordState.h"

namespace uking::query {

s32 CheckMasterSwordState::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr = *botw::guest_to_host<be<u32>>(0x10469978u);
    void* sword = botw::abi::call<void*>(0x02eb6d00u, botw::guest_to_host<void>(mgr));
    if (!sword)
        return 3;
    return botw::abi::call<s32>(0x03084840u, sword);
#else
    return 3;
#endif
}

BOTW_EXPORT(0x02a67ad4, &CheckMasterSwordState::doQuery);

} // namespace uking::query
