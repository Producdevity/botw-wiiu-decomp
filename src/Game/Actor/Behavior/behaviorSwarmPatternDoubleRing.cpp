// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSwarmPatternDoubleRing.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

#include <numbers>

namespace uking::behavior {

void SwarmPatternDoubleRing::destroy(SwarmPatternDoubleRing* self, u32 flags) {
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

void SwarmPatternDoubleRing::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029c8a18u, this);
    getStaticParam(&mRadius, "Radius");
    getStaticParam(&mCenterOffsetHalf, "CenterOffsetHalf");
#endif
}

void SwarmPatternDoubleRing::enter() {
    botw::abi::call<void>(0x029c8a0cu, this);

    auto* swarm = dynamicCast<SwarmActorView, RuntimeType{0x104879bcu, 0x104879c8u, 0x101839e0u}>(
        actorView(mActor));
    if (swarm == nullptr)
        return;

    const s32 count = swarm->mSubActors.size();
    const s32 per_ring = count / 2;
    const f32 radius = *mRadius;
    const f32 center_offset = *mCenterOffsetHalf;
    const f32 angle_step = 2.0f * std::numbers::pi_v<f32> / static_cast<f32>(per_ring);
    for (s32 i = 0; i < count; ++i) {
        const s32 ring = divide(i, per_ring);
        const s32 index = i - ring * per_ring;
        botw::GuestLocal<sead::Vector3f> pos(sead::Vector3f{0.0f, radius, 0.0f});
        botw::abi::call<void>(0x037ce5f0u, pos.ptr(), angle_step * static_cast<f32>(index));
        const f32 x = pos->x;
        pos->x = ring == 0 ? x + center_offset : x - center_offset;
        detail::ptrOf(swarm->mSubActors[static_cast<u32>(i)])->mHomePos = *pos;
    }
}

BOTW_EXPORT(0x029e0988, &SwarmPatternDoubleRing::enter);
BOTW_EXPORT(0x029e0930, &SwarmPatternDoubleRing::destroy);
BOTW_EXPORT(0x029e0b88, &SwarmPatternDoubleRing::loadParams);

} // namespace uking::behavior
