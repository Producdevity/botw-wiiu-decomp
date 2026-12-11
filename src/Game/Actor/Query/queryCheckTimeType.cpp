// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckTimeType.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct TimeMgrView {
    BOTW_PAD(0x00, 0x18);
    be<u32> mTimeType;
};
BOTW_CHECK_OFFSET(TimeMgrView, mTimeType, 0x18);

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

s32 CheckTimeType::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr_addr = *botw::guest_to_host<be<u32>>(0x1047be88u);
    if (!mgr_addr)
        return 0;
    const auto* mgr = botw::guest_to_host<const WorldMgrView>(mgr_addr);
    if (static_cast<u32>(mgr->mMgrCount) == 0u)
        return 0;
    const TimeMgrView* time_mgr = mgr->mMgrs.get()[0].get();
    if (!time_mgr)
        return 0;
    const u32 time_type = static_cast<u32>(time_mgr->mTimeType);
    if (time_type > 7u)
        return 0;
    return static_cast<s32>(time_type);
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a7cc28, &CheckTimeType::doQuery);

} // namespace uking::query
