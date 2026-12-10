// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetDefenselessInAirDCCallback.h"

namespace uking::behavior {

void SetDefenselessInAirDCCallback::destroy(SetDefenselessInAirDCCallback* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029d4e90u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SetDefenselessInAirDCCallback::calc() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029d4f20u, this);
    auto* actor = static_cast<void*>(mActor);
    if (!actor)
        return;
    const auto* vtable = static_cast<const be<u32>*>(static_cast<const void*>(mVtable));
    const u32 get_cb_fn = static_cast<u32>(vtable[0x74u / 4u]);
    if (botw::abi::call<s32>(0x02c1b6c0u, actor, 0u) != 0) {
        auto* cb = botw::abi::call<void*>(get_cb_fn, this);
        botw::abi::call<void>(0x0294f828u, actor, cb);
    } else {
        auto* cb = botw::abi::call<void*>(get_cb_fn, this);
        const s32 priority = static_cast<s32>(*mPriorityParam);
        botw::abi::call<void>(0x0294f720u, actor, priority, cb);
    }
#endif
}

BOTW_EXPORT(0x029d4fb8, &SetDefenselessInAirDCCallback::destroy);
BOTW_EXPORT(0x029d500c, &SetDefenselessInAirDCCallback::calc);

} // namespace uking::behavior
