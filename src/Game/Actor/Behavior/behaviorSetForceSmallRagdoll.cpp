// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetForceSmallRagdoll.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct EnemyRagdollView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0x91e);
    be<u16> mRagdollFlags;
};
BOTW_CHECK_OFFSET(EnemyRagdollView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(EnemyRagdollView, mRagdollFlags, 0xa0a);
#endif
} // namespace

void SetForceSmallRagdoll::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<EnemyRagdollView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10180f38u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0)
        actor->mRagdollFlags = static_cast<u16>(static_cast<u16>(actor->mRagdollFlags) | 0x200u);
#endif
}

void SetForceSmallRagdoll::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<EnemyRagdollView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104867bcu);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104867b8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10180f38u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0)
        actor->mRagdollFlags = static_cast<u16>(static_cast<u16>(actor->mRagdollFlags) & ~0x200u);
#endif
}

BOTW_EXPORT(0x029d58b4, &SetForceSmallRagdoll::enter);
BOTW_EXPORT(0x029d5944, &SetForceSmallRagdoll::leave);

} // namespace uking::behavior
