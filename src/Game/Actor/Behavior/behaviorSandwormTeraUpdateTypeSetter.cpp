// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSandwormTeraUpdateTypeSetter.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct SandwormActorView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0xeac);
    be<u32> mTeraUpdateType;
};
BOTW_CHECK_OFFSET(SandwormActorView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(SandwormActorView, mTeraUpdateType, 0xf98);
#endif
} // namespace

void SandwormTeraUpdateTypeSetter::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<SandwormActorView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x10488d50u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x1048a3b0u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017ffe8u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
        return;
    const u32 mode = static_cast<u32>(*mUpdateType);
    if (mode == 0u)
        actor->mTeraUpdateType = 2u;
    else if (mode == 1u)
        actor->mTeraUpdateType = 1u;
    else
        actor->mTeraUpdateType = 0u;
#endif
}

void SandwormTeraUpdateTypeSetter::leave() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<SandwormActorView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x10488d50u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x1048a3b0u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017ffe8u;
    }
    if (!actor)
        return;
    const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, actor, rtti) != 0)
        actor->mTeraUpdateType = 0u;
#endif
}

BOTW_EXPORT(0x029d2554, &SandwormTeraUpdateTypeSetter::enter);
BOTW_EXPORT(0x029d2614, &SandwormTeraUpdateTypeSetter::leave);

} // namespace uking::behavior
