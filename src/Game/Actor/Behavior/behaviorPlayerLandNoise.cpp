// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPlayerLandNoise.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct PlayerActorView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(PlayerActorView, mVtable, 0xe8);
#endif
} // namespace

void PlayerLandNoise::destroy(PlayerLandNoise* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029c8610u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void PlayerLandNoise::calc() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<PlayerActorView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x10486320u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10486324u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017f478u;
    }
    if (actor) {
        const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
        if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
            const u32 is_quiet_fn = static_cast<u32>(actor->mVtable[0x61c / 4]);
            if (botw::abi::call<s32>(is_quiet_fn, actor) != 0)
                return;
        }
    }
    botw::abi::call<void>(0x029c4460u, this);
#endif
}

BOTW_EXPORT(0x029ce868, &PlayerLandNoise::destroy);
BOTW_EXPORT(0x029ce8c4, &PlayerLandNoise::calc);

} // namespace uking::behavior
