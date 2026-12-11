// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryWhatMoonName.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct WorldMgrView {
    BOTW_PAD(0x00, 0x45c);
    be<u32> mMgrCount;
    BOTW_PAD(0x460, 0x04);
    gptr<gptr<void>> mMgrs;
};
BOTW_CHECK_OFFSET(WorldMgrView, mMgrCount, 0x45c);
BOTW_CHECK_OFFSET(WorldMgrView, mMgrs, 0x464);
#endif
} // namespace

s32 WhatMoonName::doQuery() {
#if BOTW_GUEST_LAYOUT
    const auto* mgr =
        botw::guest_to_host<const WorldMgrView>(*botw::guest_to_host<be<u32>>(0x1047be88u));
    void* time_mgr = nullptr;
    if (static_cast<u32>(mgr->mMgrCount) != 0u)
        time_mgr = mgr->mMgrs.get()[0].get();
    return botw::abi::call<s32>(0x0365e34cu, time_mgr);
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02aa93e8, &WhatMoonName::doQuery);

} // namespace uking::query
