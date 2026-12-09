// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryWhatDungeonType.h"

namespace uking::query {

s32 WhatDungeonType::doQuery() {
#if BOTW_GUEST_LAYOUT
    u32 mgr = *botw::guest_to_host<be<u32>>(0x1047be88u);
    return static_cast<s32>(botw::abi::call<u8>(0x03679d88u, botw::guest_to_host<void>(mgr)));
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02aa8bb4, &WhatDungeonType::doQuery);

} // namespace uking::query
