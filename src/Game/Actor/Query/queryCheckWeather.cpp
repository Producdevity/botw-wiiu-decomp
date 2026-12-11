// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckWeather.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct WorldMgrWeatherView {
    BOTW_PAD(0x00, 0x45c);
    be<u32> mCount;
    BOTW_PAD(0x460, 0x04);
    gptr<gptr<void>> mSubMgrs;
};
BOTW_CHECK_OFFSET(WorldMgrWeatherView, mCount, 0x45c);
BOTW_CHECK_OFFSET(WorldMgrWeatherView, mSubMgrs, 0x464);
#endif
} // namespace

s32 CheckWeather::doQuery() {
#if BOTW_GUEST_LAYOUT
    const auto* world_mgr = static_cast<const WorldMgrWeatherView*>(
        *botw::guest_to_host<gptr<const WorldMgrWeatherView>>(0x1047be88u));
    if (!world_mgr)
        return 0;

    void* weather_mgr = static_cast<u32>(world_mgr->mCount) > 3u
                            ? static_cast<void*>(world_mgr->mSubMgrs[3])
                            : nullptr;
    if (!weather_mgr)
        return 0;

    const u32 weather = botw::abi::call<u32>(0x0366ad14u, weather_mgr);
    if (weather < 2u)
        return 0;
    if (weather <= 3u || weather == 8u)
        return botw::abi::call<s32>(0x033a15d4u, 1) != 0 ? 1 : 0;
    if (weather < 8u) {
        static constexpr u8 kWeatherResult[8] = {0, 0, 0, 0, 2, 2, 3, 3};
        return kWeatherResult[weather];
    }
    return 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a802f0, &CheckWeather::doQuery);

} // namespace uking::query
