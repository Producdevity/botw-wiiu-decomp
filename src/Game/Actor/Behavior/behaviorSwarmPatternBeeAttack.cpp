// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSwarmPatternBeeAttack.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

#include <cmath>

namespace uking::behavior {

void SwarmPatternBeeAttack::destroy(SwarmPatternBeeAttack* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029c89b4u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SwarmPatternBeeAttack::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c8a18u, this);
    getStaticParam(&mDepth, "Depth");
    getStaticParam(&mWidth, "Width");
#endif
}

void SwarmPatternBeeAttack::calc() {
    botw::abi::call<void>(0x029c8a10u, this);

    auto* swarm = dynamicCast<SwarmActorView, RuntimeType{0x104879bcu, 0x104879c8u, 0x101836c0u}>(
        actorView(mActor));
    if (swarm == nullptr)
        return;

    // Two wedges, one behind the other, that open to both sides behind their leader.
    static constexpr f32 kSpacing = 0.1f;
    static constexpr f32 kWedgeDistance = -0.5f;

    const s32 count = swarm->mSubActors.size();
    const s32 per_wedge = count / 2;
    for (s32 i = 0; i < count; ++i) {
        auto* sub_actor = detail::ptrOf(swarm->mSubActors[static_cast<u32>(i)]);
        if (sub_actor == nullptr)
            continue;
        const s32 wedge = divide(i, per_wedge);
        const s32 rest = i - wedge * per_wedge;
        const s32 row = divide(rest, per_wedge);
        const s32 index = rest - row * per_wedge;
        const f32 row_depth = -(static_cast<f32>(row) * kSpacing);
        if (index == 0) {
            sub_actor->mHomePos = {0.0f, 0.0f, row_depth};
            continue;
        }
        const f32 depth = std::fma(static_cast<f32>(-index), kSpacing, row_depth) +
                          kWedgeDistance * static_cast<f32>(wedge);
        const f32 side = static_cast<f32>(index) * kSpacing;
        sub_actor->mHomePos = {(index & 1) == 0 ? side : -side, 0.0f, depth};
    }
}

BOTW_EXPORT(0x029df748, &SwarmPatternBeeAttack::calc);
BOTW_EXPORT(0x029df6ec, &SwarmPatternBeeAttack::destroy);
BOTW_EXPORT(0x029df950, &SwarmPatternBeeAttack::loadParams);

} // namespace uking::behavior
