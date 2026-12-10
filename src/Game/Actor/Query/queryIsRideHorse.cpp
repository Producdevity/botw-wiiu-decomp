// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Query/queryIsRideHorse.h"

namespace uking::query {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorVtableView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const void> mVtable;
};
BOTW_CHECK_OFFSET(ActorVtableView, mVtable, 0xe8);

struct HorseRideView {
    BOTW_PAD(0x00, 0x18);
    be<u16> mFlags;
};
BOTW_CHECK_OFFSET(HorseRideView, mFlags, 0x18);
#endif
} // namespace

s32 IsRideHorse::doQuery() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorVtableView*>(static_cast<void*>(mActor));
    if (!actor)
        return 0;
    const u32 fn1 = *botw::guest_to_host<be<u32>>(actor->mVtable.raw() + 0x414u);
    if (!botw::abi::call<void*>(fn1, actor))
        return 0;
    const u32 fn2 = *botw::guest_to_host<be<u32>>(actor->mVtable.raw() + 0x414u);
    const auto* info = botw::abi::call<const HorseRideView*>(fn2, actor);
    return (static_cast<u16>(info->mFlags) & 1u) != 0u ? 1 : 0;
#else
    return 0;
#endif
}

BOTW_EXPORT(0x02aa0b70, &IsRideHorse::doQuery);

} // namespace uking::query
