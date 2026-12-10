// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorNavMeshNonAvoidPlayer.h"

namespace uking::behavior {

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

} // namespace uking::behavior
