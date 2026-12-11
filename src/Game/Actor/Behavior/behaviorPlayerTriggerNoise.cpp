// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPlayerTriggerNoise.h"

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

void PlayerTriggerNoise::enter() {
#if BOTW_GUEST_LAYOUT
    f32 scale = static_cast<f32>(*mNoiseScale);
    auto* actor = reinterpret_cast<PlayerActorView*>(static_cast<void*>(mActor));
    auto* guard = botw::guest_to_host<be<u32>>(0x10486320u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10486324u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017f6f4u;
    }
    if (actor) {
        const u32 check_fn = static_cast<u32>(actor->mVtable[3]);
        if (botw::abi::call<s32>(check_fn, actor, rtti) != 0) {
            const u32 get_mult_fn = static_cast<u32>(actor->mVtable[0x9fc / 4]);
            scale *= botw::abi::call<f32>(get_mult_fn, actor);
        }
    }
    botw::abi::call<void>(0x0294e104u, static_cast<void*>(mActor), 1u, 0u, scale);
    mSkipTrigger = 1u;
#endif
}

void PlayerTriggerNoise::calc() {
#if BOTW_GUEST_LAYOUT
    if (mSkipTrigger != 0) {
        mSkipTrigger = 0;
        return;
    }
    botw::abi::tail_call<void>(0x0294e104u, static_cast<void*>(mActor), 1u, 0u, 0.0f);
#endif
}

BOTW_EXPORT(0x029cf7a4, &PlayerTriggerNoise::enter);
BOTW_EXPORT(0x029cf884, &PlayerTriggerNoise::calc);

} // namespace uking::behavior
