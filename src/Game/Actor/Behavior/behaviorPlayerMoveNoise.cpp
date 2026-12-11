// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPlayerMoveNoise.h"

#include <cmath>

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorVelView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0x170);
    be<f32> mVelX;
    be<f32> mVelY;
    be<f32> mVelZ;
};
BOTW_CHECK_OFFSET(ActorVelView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(ActorVelView, mVelX, 0x25c);
BOTW_CHECK_OFFSET(ActorVelView, mVelZ, 0x264);
#endif
} // namespace

void PlayerMoveNoise::calc() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorVelView*>(mActor.get());
    f32 speed = 0.0f;
    if (*mIsUse3DVel != 0u) {
        speed = botw::abi::call<f32>(0x03c6fcf0u, &actor->mVelX);
    } else {
        const f32 vx = static_cast<f32>(actor->mVelX);
        const f32 vz = static_cast<f32>(actor->mVelZ);
        const f32 sq = std::fma(vx, vx, vz * vz);
        const f32 eps = static_cast<f32>(*botw::guest_to_host<be<f32>>(0x1017f590u));
        if (sq > eps) {
            speed = std::sqrt(sq);
        } else {
            speed = eps * sq;
        }
    }

    f32 noise = static_cast<f32>(*mNoiseScale) * (speed / static_cast<f32>(*mSpeedMax));

    auto* guard = botw::guest_to_host<be<u32>>(0x10486320u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10486324u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017f554u;
    }

    auto* actor_cur = reinterpret_cast<ActorVelView*>(mActor.get());
    if (actor_cur) {
        const u32 check_fn = static_cast<u32>(actor_cur->mVtable[3]);
        if (botw::abi::call<s32>(check_fn, actor_cur, rtti) != 0) {
            const u32 vtbl_fn1 = static_cast<u32>(actor_cur->mVtable[0x9fc / 4]);
            const u32 vtbl_fn2 = static_cast<u32>(actor_cur->mVtable[0xa04 / 4]);
            const f32 num = botw::abi::call<f32>(vtbl_fn1, actor_cur);
            const f32 den = botw::abi::call<f32>(vtbl_fn2, actor_cur);
            noise *= (num / den);
        }
    }

    const f32 max_noise = static_cast<f32>(*mNoiseMax);
    if (noise > max_noise)
        noise = max_noise;

    botw::abi::call<void>(0x0294e104u, mActor.get(), 1, 0, noise);
#endif
}

void PlayerMoveNoise::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x0294e104u, static_cast<void*>(mActor), 1, 0, 0.0f);
#endif
}

BOTW_EXPORT(0x029cedc4, &PlayerMoveNoise::calc);
BOTW_EXPORT(0x029cef90, &PlayerMoveNoise::leave);

} // namespace uking::behavior
