// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSwarmPatternMovingSphere.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

SwarmPatternMovingSphere* SwarmPatternMovingSphere::construct(SwarmPatternMovingSphere* self,
                                                              const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<SwarmPatternMovingSphere*>(
            kOperatorNew, static_cast<u32>(sizeof(SwarmPatternMovingSphere)));
    if (self) {
        botw::abi::call<void>(0x029df130u, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x10183c04u);
        self->mCount_s = nullptr;
        self->mRadius_s = nullptr;
        self->mSpeed_s = nullptr;
        self->mTimer = 0.0f;
        std::memset(detail::fieldPtr(self, 0x34), 0, 8);
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

void SwarmPatternMovingSphere::destroy(SwarmPatternMovingSphere* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x029df1c0u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SwarmPatternMovingSphere::calc() {
    botw::abi::call<void>(0x029df2b0u, this);
    botw::abi::call<void>(0x037924b4u, &mTimer);

    auto* swarm = dynamicCast<SwarmActorView, RuntimeType{0x104879bcu, 0x104879c8u, 0x10183ba8u}>(
        actorView(mActor));
    if (swarm == nullptr)
        return;

    const s32 count = static_cast<s32>(*detail::ptrOf(mCount_s));
    const f32 radius = static_cast<f32>(*detail::ptrOf(mRadius_s));
    const f32 speed = static_cast<f32>(*detail::ptrOf(mSpeed_s));
    if (count <= 0)
        return;

    const f32 count_f = static_cast<f32>(count);
    const f32 two_pi = detail::readGlobal<f32>(0x10183bd0u);
    const f32 one = detail::readGlobal<f32>(0x10183bbcu);
    const f32 jitter_bias = detail::readGlobal<f32>(0x10183bc0u);
    const f32 jitter_scale = detail::readGlobal<f32>(0x10183bc4u);
    sead::Random* rng = globalRandom();

    for (s32 i = 0; i < count; ++i) {
        const f32 base_angle = (two_pi * static_cast<f32>(i)) / count_f;
        botw::GuestLocal<sead::Vector3f> rot_vec;
        std::memcpy(rot_vec.ptr(), detail::globalPtr(0x10549de8u), sizeof(sead::Vector3f));
        botw::abi::call<void>(0x037ce5f0u, rot_vec.ptr(), base_angle);

        const s32 sign = (i & 1) == 0 ? -1 : 1;
        const f32 spin =
            std::fmaf(speed, static_cast<f32>(mTimer), base_angle) * static_cast<f32>(sign);
        botw::GuestLocal<sead::Vector3f> euler;
        euler->x = static_cast<f32>(rot_vec->x) * spin;
        euler->y = static_cast<f32>(rot_vec->y) * spin;
        euler->z = static_cast<f32>(rot_vec->z) * spin;

        botw::GuestLocal<std::array<be<f32>, 9>> mtx;
        botw::abi::call<void>(0x020344ecu, mtx.ptr(), euler.ptr());

        const f32 vx = detail::readGlobal<f32>(0x10549df4u) * radius;
        const f32 vy = detail::readGlobal<f32>(0x10549df8u) * radius;
        const f32 vz = detail::readGlobal<f32>(0x10549dfcu) * radius;

        const f32 ox =
            std::fmaf(static_cast<f32>((*mtx)[2]), vz,
                      std::fmaf(static_cast<f32>((*mtx)[0]), vx, static_cast<f32>((*mtx)[1]) * vy));
        const f32 oy =
            std::fmaf(static_cast<f32>((*mtx)[5]), vz,
                      std::fmaf(static_cast<f32>((*mtx)[3]), vx, static_cast<f32>((*mtx)[4]) * vy));
        const f32 oz =
            std::fmaf(static_cast<f32>((*mtx)[8]), vz,
                      std::fmaf(static_cast<f32>((*mtx)[6]), vx, static_cast<f32>((*mtx)[7]) * vy));

        const f32 jx = std::fmaf(std::bit_cast<f32>((rng->getU32() >> 9u) | 0x3f800000u) - one,
                                 jitter_scale, jitter_bias);
        const f32 jy = std::fmaf(std::bit_cast<f32>((rng->getU32() >> 9u) | 0x3f800000u) - one,
                                 jitter_scale, jitter_bias);
        const f32 jz = std::fmaf(std::bit_cast<f32>((rng->getU32() >> 9u) | 0x3f800000u) - one,
                                 jitter_scale, jitter_bias);

        SwarmSubActor* sub = detail::ptrOf(swarm->mSubActors[static_cast<u32>(i)]);
        if (sub != nullptr) {
            sub->mOffset.x = ox + jx;
            sub->mOffset.y = oy + jy;
            sub->mOffset.z = oz + jz;
        }
    }
}

BOTW_EXPORT(0x029e1240, &SwarmPatternMovingSphere::construct);
BOTW_EXPORT(0x029e12f8, &SwarmPatternMovingSphere::destroy);
BOTW_EXPORT(0x029e1464, &SwarmPatternMovingSphere::calc);

} // namespace uking::behavior
