// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckRainRatio.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct WeatherMgrView {
    BOTW_PAD(0x00, 0x2cc);
    be<f32> mRainRatio;
};
BOTW_CHECK_OFFSET(WeatherMgrView, mRainRatio, 0x2cc);

struct WorldMgrView {
    BOTW_PAD(0x00, 0x45c);
    be<u32> mMgrCount;
    BOTW_PAD(0x460, 0x04);
    gptr<gptr<WeatherMgrView>> mMgrs;
};
BOTW_CHECK_OFFSET(WorldMgrView, mMgrCount, 0x45c);
BOTW_CHECK_OFFSET(WorldMgrView, mMgrs, 0x464);
#endif
} // namespace

s32 CheckRainRatio::doQuery() {
#if BOTW_GUEST_LAYOUT
    const u32 mgr_addr = *botw::guest_to_host<be<u32>>(0x1047be88u);
    if (!mgr_addr)
        return 0;
    const auto* mgr = botw::guest_to_host<const WorldMgrView>(mgr_addr);
    const WeatherMgrView* weather = nullptr;
    if (static_cast<u32>(mgr->mMgrCount) > 3u)
        weather = mgr->mMgrs.get()[3].get();
    if (!weather)
        return 0;
    const f32 rain_ratio = static_cast<f32>(weather->mRainRatio);
    const f32 threshold = static_cast<f32>(*mRainRatio);
    return !(rain_ratio < threshold) ? 1 : 0;
#else
    return 0;
#endif
}

void CheckRainRatio::loadParams() { getDynamicParam(&mRainRatio, "RainRatio"); }

void CheckRainRatio::loadParams(const evfl::QueryArg& arg) {
    loadFloat(arg.param_accessor, "RainRatio");
}

BOTW_EXPORT(0x02a74ab0, &CheckRainRatio::doQuery);

BOTW_EXPORT_OVERLOAD(0x02a74b04, void (CheckRainRatio::*)(const evfl::QueryArg&),
                     &CheckRainRatio::loadParams);
BOTW_EXPORT_OVERLOAD(0x02a74b48, void (CheckRainRatio::*)(), &CheckRainRatio::loadParams);

} // namespace uking::query
