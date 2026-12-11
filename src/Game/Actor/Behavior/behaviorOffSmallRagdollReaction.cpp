// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOffSmallRagdollReaction.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorRagdollReactionView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0x61c);
    u8 mReactionFlags;
};
BOTW_CHECK_OFFSET(ActorRagdollReactionView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(ActorRagdollReactionView, mReactionFlags, 0x708);
#endif
} // namespace

void OffSmallRagdollReaction::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorRagdollReactionView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x10485ce0u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10485ce4u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017e8c4u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
        const u8 prev = static_cast<u8>(actor->mReactionFlags & 1u);
        mSavedFlag = prev;
        if (prev != 0u)
            actor->mReactionFlags = static_cast<u8>(actor->mReactionFlags & ~1u);
    }
#endif
}

void OffSmallRagdollReaction::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorRagdollReactionView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x10485ce0u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10485ce4u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017e8c4u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
        if (mSavedFlag != 0u)
            actor->mReactionFlags = static_cast<u8>(actor->mReactionFlags | 1u);
    }
#endif
}

BOTW_EXPORT(0x029ca3e8, &OffSmallRagdollReaction::enter);
BOTW_EXPORT(0x029ca494, &OffSmallRagdollReaction::leave);

} // namespace uking::behavior
