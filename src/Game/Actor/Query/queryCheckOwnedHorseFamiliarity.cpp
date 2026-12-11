// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryCheckOwnedHorseFamiliarity.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct HorseMgrView {
    BOTW_PAD(0x00, 0x10);
    be<u32> mLink;
};
BOTW_CHECK_OFFSET(HorseMgrView, mLink, 0x10);

struct HorseActorView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(HorseActorView, mVtable, 0xe8);
#endif
} // namespace

s32 CheckOwnedHorseFamiliarity::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto mgr = *botw::guest_to_host<const gptr<HorseMgrView>>(0x1046d780u);
    if (!mgr)
        return 0;
    if (botw::abi::call<s32>(0x0378da88u, &mgr->mLink) == 0)
        return 0;
    auto* horse = botw::abi::call<HorseActorView*>(0x0378de50u, &mgr->mLink, 0u, 0u);
    auto* guard = botw::guest_to_host<be<u32>>(0x1048688cu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104868f0u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10192224u;
    }
    if (!horse)
        return 0;
    const u32 check_fn = static_cast<u32>(horse->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, horse, rtti) == 0)
        return 0;
    const f32 fam = botw::abi::call<f32>(0x032e429cu, horse);
    const f32 c0 = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10192428u));
    const f32 c3 = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10192420u));
    const f32 c2 = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10192424u));
    if (fam < c0) {
        const f32 c1 = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1019242cu));
        if (!(c1 > fam))
            return 0;
    } else if (fam < c2) {
        return 1;
    }
    if (!(c2 > fam) && fam < c3)
        return 2;
    if (fam == c3)
        return 3;
    return 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02a6a154, &CheckOwnedHorseFamiliarity::doQuery);

} // namespace uking::query
