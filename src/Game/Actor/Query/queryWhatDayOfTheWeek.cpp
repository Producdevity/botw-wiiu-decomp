// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryWhatDayOfTheWeek.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct TimeMgrView {
    BOTW_PAD(0x00, 0x11c);
    be<s32> mDay;
};
BOTW_CHECK_OFFSET(TimeMgrView, mDay, 0x11c);

struct WorldMgrView {
    BOTW_PAD(0x00, 0x45c);
    be<u32> mMgrCount;
    BOTW_PAD(0x460, 0x04);
    gptr<gptr<TimeMgrView>> mMgrs;
};
BOTW_CHECK_OFFSET(WorldMgrView, mMgrCount, 0x45c);
BOTW_CHECK_OFFSET(WorldMgrView, mMgrs, 0x464);
#endif
} // namespace

s32 WhatDayOfTheWeek::doQuery() {
#if BOTW_GUEST_LAYOUT
    const auto* mgr =
        botw::guest_to_host<const WorldMgrView>(*botw::guest_to_host<be<u32>>(0x1047be88u));
    const TimeMgrView* time_mgr = nullptr;
    if (static_cast<u32>(mgr->mMgrCount) != 0u)
        time_mgr = mgr->mMgrs.get()[0].get();
    const s32 day = static_cast<s32>(time_mgr->mDay);
    return static_cast<s32>(static_cast<u8>(day % 7));
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02aa835c, &WhatDayOfTheWeek::doQuery);

} // namespace uking::query
