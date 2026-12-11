// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorInvincible.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorInvincibleView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(ActorInvincibleView, mVtable, 0xe8);

struct DamageMgrView {
    BOTW_PAD(0x00, 0x18);
    u8 mInvincible;
    BOTW_PAD(0x19, 3);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(DamageMgrView, mInvincible, 0x18);
BOTW_CHECK_OFFSET(DamageMgrView, mVtable, 0x1c);

void setInvincibleState(void* raw_actor, u8 state) {
    auto* actor = reinterpret_cast<ActorInvincibleView*>(raw_actor);
    const u32 get_dmg_fn = static_cast<u32>(actor->mVtable[0x3fc / 4]);
    auto* dmg = botw::abi::call<DamageMgrView*>(get_dmg_fn, actor);
    auto* guard1 = botw::guest_to_host<be<u32>>(0x10486254u);
    auto* rtti1 = botw::guest_to_host<be<u32>>(0x10486510u);
    if (static_cast<u32>(*guard1) == 0u) {
        *guard1 = 1u;
        *rtti1 = 0x1017d3e4u;
    }
    if (dmg) {
        const u32 check_dmg = static_cast<u32>(dmg->mVtable[3]);
        if (botw::abi::call<s32>(check_dmg, dmg, rtti1) != 0)
            dmg->mInvincible = state;
    }

    auto* guard2 = botw::guest_to_host<be<u32>>(0x10485ce0u);
    auto* rtti2 = botw::guest_to_host<be<u32>>(0x10485ce4u);
    if (static_cast<u32>(*guard2) == 0u) {
        *guard2 = 1u;
        *rtti2 = 0x1017d3f4u;
    }
    if (!actor)
        return;
    const u32 check_act = static_cast<u32>(actor->mVtable[3]);
    if (botw::abi::call<s32>(check_act, actor, rtti2) == 0)
        return;
    const u32 get_sub_fn = static_cast<u32>(actor->mVtable[0x4fc / 4]);
    if (void* sub = botw::abi::call<void*>(get_sub_fn, actor))
        botw::abi::call<void>(0x02af8cf0u, sub, static_cast<u32>(state));
}
#endif
} // namespace

void Invincible::enter() {
#if BOTW_GUEST_LAYOUT
    setInvincibleState(static_cast<void*>(mActor), 1u);
#endif
}

void Invincible::leave() {
#if BOTW_GUEST_LAYOUT
    setInvincibleState(static_cast<void*>(mActor), 0u);
#endif
}

BOTW_EXPORT(0x029c3f08, &Invincible::enter);
BOTW_EXPORT(0x029c4030, &Invincible::leave);

} // namespace uking::behavior
