// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorNavMeshNonAvoidPlayer.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct NavActorView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(NavActorView, mVtable, 0xe8);

struct PlayerHandle {
    u8 mValid;
    BOTW_PAD(0x01, 3);
    gptr<void> mTarget;
    u8 mFlag;
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(PlayerHandle, 0x0c);
#endif
} // namespace

void NavMeshNonAvoidPlayer::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<NavActorView*>(static_cast<void*>(mActor));
    const u32 get_nav_fn = static_cast<u32>(actor->mVtable[0x16cu / 4u]);
    const u32 nav = botw::abi::call<u32>(get_nav_fn, actor);
    if (nav == 0u)
        return;
    botw::GuestLocal<PlayerHandle> handle{};
    handle->mValid = 0;
    handle->mTarget = gptr<void>::from_raw(0u);
    handle->mFlag = 0;
    botw::abi::call<void>(0x02d41c94u, handle.ptr());
    const u32 player = botw::abi::call<u32>(0x030e16f8u, handle.ptr());
    if (player != 0u)
        mNavMeshHandle = botw::abi::call<u32>(0x0347145cu, nav, player);
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
#endif
}

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorVtableView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ActorVtableView, mVtable, 0xe8);
#endif
} // namespace

void NavMeshNonAvoidPlayer::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorVtableView*>(static_cast<const void*>(mActor));
    const u32 fn = static_cast<u32>(actor->mVtable[0x16cu / 4u]);
    if (auto* nav = botw::abi::call<void*>(fn, static_cast<void*>(mActor))) {
        botw::GuestLocal<be<u32>> handle(static_cast<u32>(mNavMeshHandle));
        botw::abi::call<void>(0x034715e8u, nav, handle.ptr());
    }
#endif
}

BOTW_EXPORT(0x029c66a8, &NavMeshNonAvoidPlayer::leave);

BOTW_EXPORT(0x029c660c, &NavMeshNonAvoidPlayer::enter);

} // namespace uking::behavior
