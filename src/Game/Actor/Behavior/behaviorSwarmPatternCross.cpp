// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSwarmPatternCross.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

#include <cmath>

namespace uking::behavior {

void SwarmPatternCross::destroy(SwarmPatternCross* self, u32 flags) {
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

void SwarmPatternCross::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c8a18u, this);
    getStaticParam(&mWidth, "Width");
#endif
}

void SwarmPatternCross::enter() {
    botw::abi::call<void>(0x029c8a0cu, this);

    auto* swarm = dynamicCast<SwarmActorView, RuntimeType{0x104879bcu, 0x104879c8u, 0x101837d0u}>(
        actorView(mActor));
    if (swarm == nullptr)
        return;

    const s32 count = swarm->mSubActors.size();
    const s32 per_line = count / 2;
    const f32 width = *mWidth;
    const f32 half_width = width * 0.5f;
    const f32 spacing = width / static_cast<f32>(per_line);
    for (s32 i = 0; i < count; ++i) {
        sead::Vector3f pos;
        if (i < per_line) {
            const f32 depth = globalRandom()->getF32() * 0.1f;
            const f32 along = std::fma(spacing, static_cast<f32>(i), -half_width);
            pos = {along, along, depth};
        } else {
            const f32 index = static_cast<f32>(i - per_line);
            pos = {std::fma(spacing, index, -half_width), std::fma(-spacing, index, half_width),
                   0.0f};
        }
        detail::ptrOf(swarm->mSubActors[static_cast<u32>(i)])->mHomePos = pos;
    }
}

BOTW_EXPORT(0x029dfce4, &SwarmPatternCross::enter);
BOTW_EXPORT(0x029dfc8c, &SwarmPatternCross::destroy);
BOTW_EXPORT(0x029dff40, &SwarmPatternCross::loadParams);

} // namespace uking::behavior
