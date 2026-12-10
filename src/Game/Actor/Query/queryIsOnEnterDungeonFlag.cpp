// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsOnEnterDungeonFlag.h"

namespace uking::query {

s32 IsOnEnterDungeonFlag::doQuery() {
#if BOTW_GUEST_LAYOUT
    void* obj = botw::abi::call<void*>(0x02c4fe90u);
    return botw::abi::call<s32>(0x02e1d134u, obj, 0);
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a9c5b0, &IsOnEnterDungeonFlag::doQuery);

} // namespace uking::query
