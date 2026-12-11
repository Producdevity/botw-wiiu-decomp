// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryWhatCurrentItem.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct CurrentItemMgrView {
    BOTW_PAD(0x00, 0x4c);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(CurrentItemMgrView, mFlags, 0x4c);
#endif
} // namespace

s32 WhatCurrentItem::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto mgr = *botw::guest_to_host<const gptr<CurrentItemMgrView>>(0x10463798u);
    if (!mgr)
        return 0;
    const s32 item = botw::abi::call<s32>(0x02a2d71cu, static_cast<CurrentItemMgrView*>(mgr));
    const u32 flags = static_cast<u32>(mgr->mFlags);
    if ((flags & 0x20u) != 0u)
        return 8;
    if (item == 0)
        return 1;
    if (item == 1)
        return 2;
    if ((flags & 0x10u) == 0u)
        return 0;
    const u32 uitem = static_cast<u32>(item);
    if (uitem < 2u)
        return 0;
    if (uitem <= 5u)
        return static_cast<s32>(*botw::guest_to_host<const u8>(0x101a120au + uitem));
    if (uitem == 7u)
        return item;
    return 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02aa7a6c, &WhatCurrentItem::doQuery);

} // namespace uking::query
