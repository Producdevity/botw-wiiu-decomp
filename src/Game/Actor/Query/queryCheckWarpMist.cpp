// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckWarpMist.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct EnvMgrView {
    BOTW_PAD(0x00, 0x3ce8c);
    be<f32> mWarpMist;
};
BOTW_CHECK_OFFSET(EnvMgrView, mWarpMist, 0x3ce8c);

struct WorldMgrView {
    BOTW_PAD(0x00, 0x45c);
    be<u32> mMgrCount;
    BOTW_PAD(0x460, 0x04);
    gptr<gptr<EnvMgrView>> mMgrs;
};
BOTW_CHECK_OFFSET(WorldMgrView, mMgrCount, 0x45c);
BOTW_CHECK_OFFSET(WorldMgrView, mMgrs, 0x464);
#endif
} // namespace

s32 CheckWarpMist::doQuery() {
#if BOTW_GUEST_LAYOUT
    const auto* mgr =
        botw::guest_to_host<const WorldMgrView>(*botw::guest_to_host<be<u32>>(0x1047be88u));
    const EnvMgrView* env = nullptr;
    if (static_cast<u32>(mgr->mMgrCount) > 6u)
        env = mgr->mMgrs.get()[6].get();
    const f32 threshold = static_cast<f32>(*botw::guest_to_host<be<f32>>(0x101971f0u));
    return static_cast<f32>(env->mWarpMist) > threshold ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a7f1a0, &CheckWarpMist::doQuery);

} // namespace uking::query
