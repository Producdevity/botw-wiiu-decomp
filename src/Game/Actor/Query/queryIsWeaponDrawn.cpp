// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsWeaponDrawn.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorWeaponView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const void> mVtable;
};
BOTW_CHECK_OFFSET(ActorWeaponView, mVtable, 0xe8);

struct WeaponStatusView {
    BOTW_PAD(0x00, 0x0c);
    u8 mIsSheathed;
};
BOTW_CHECK_OFFSET(WeaponStatusView, mIsSheathed, 0x0c);
#endif
} // namespace

s32 IsWeaponDrawn::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(0x104868f4u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104868f8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x101a01acu;
    }
    auto* actor = reinterpret_cast<ActorWeaponView*>(static_cast<void*>(mActor));
    if (!actor)
        return 0;
    const u32 check_fn = *botw::guest_to_host<be<u32>>(actor->mVtable.raw() + 0x0cu);
    if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
        return 0;
    const u32 status_fn = *botw::guest_to_host<be<u32>>(actor->mVtable.raw() + 0x314u);
    const auto* status = botw::abi::call<const WeaponStatusView*>(status_fn, actor);
    return status->mIsSheathed == 0 ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02aa40f4, &IsWeaponDrawn::doQuery);

} // namespace uking::query
