// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckDuringBloodyMoon.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct TimeMgrView {
    BOTW_PAD(0x00, 0x98);
    be<f32> mTime;
    BOTW_PAD(0x9c, 0x96);
    u8 mBloodyMoonFlag;
};
BOTW_CHECK_OFFSET(TimeMgrView, mTime, 0x98);
BOTW_CHECK_OFFSET(TimeMgrView, mBloodyMoonFlag, 0x132);

struct WorldMgrView {
    BOTW_PAD(0x00, 0x45c);
    be<u32> mSubCount;
    BOTW_PAD(0x460, 0x04);
    gptr<gptr<void>> mSubList;
};
BOTW_CHECK_OFFSET(WorldMgrView, mSubCount, 0x45c);
BOTW_CHECK_OFFSET(WorldMgrView, mSubList, 0x464);
#endif
} // namespace

s32 CheckDuringBloodyMoon::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto mgr = *botw::guest_to_host<const gptr<WorldMgrView>>(0x1047be88u);
    void* weather_mgr = nullptr;
    TimeMgrView* time_mgr = nullptr;
    if (mgr != nullptr) {
        const u32 count = static_cast<u32>(mgr->mSubCount);
        if (count > 6u)
            weather_mgr = static_cast<void*>(mgr->mSubList[6]);
        if (count != 0u)
            time_mgr = static_cast<TimeMgrView*>(static_cast<void*>(mgr->mSubList[0]));
    }
    const f32 time = static_cast<f32>(time_mgr->mTime);
    const f32 start_time = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1018d2e8u));
    if (!(time < start_time)) {
        if (botw::abi::call<s32>(0x03640becu, weather_mgr) != 0)
            return 1;
    }
    if (time_mgr->mBloodyMoonFlag == 0u)
        return 0;
    const f32 end_time = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1018d2ecu));
    return time < end_time ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a53e70, &CheckDuringBloodyMoon::doQuery);

} // namespace uking::query
