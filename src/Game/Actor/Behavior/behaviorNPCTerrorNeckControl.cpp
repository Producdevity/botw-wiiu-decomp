// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorNPCTerrorNeckControl.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct NpcActorView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(NpcActorView, mVtable, 0xe8);
#endif
} // namespace

void NPCTerrorNeckControl::destroy(NPCTerrorNeckControl* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029c7400u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

bool NPCTerrorNeckControl::init_() {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(0x029c7414u, this) == 0)
        return false;
    auto* actor = reinterpret_cast<NpcActorView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x104868f4u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x104868f8u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017e550u;
    }
    if (actor) {
        const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
        if (botw::abi::call<s32>(check_fn, actor, rtti) == 0)
            actor = nullptr;
    }
    mNpcActor = actor;
    return true;
#else
    return true;
#endif
}

BOTW_EXPORT(0x029c96bc, &NPCTerrorNeckControl::destroy);
BOTW_EXPORT(0x029c9710, &NPCTerrorNeckControl::init_);

} // namespace uking::behavior
