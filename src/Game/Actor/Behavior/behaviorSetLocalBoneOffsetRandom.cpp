// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetLocalBoneOffsetRandom.h"
#include <bit>
#include <cmath>

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
f32 nextRandRange(f32 min_v, f32 max_v) {
    const f32 diff = max_v - min_v;
    auto* rng = static_cast<void*>(*botw::guest_to_host<gptr<void>>(0x1046c948u));
    const u32 rnd = botw::abi::call<u32>(0x030c499cu, rng);
    const f32 u = std::bit_cast<f32>((rnd >> 9) | 0x3f800000u) - 1.0f;
    return std::fmaf(u, diff, min_v);
}
#endif
} // namespace

bool SetLocalBoneOffsetRandom::init_(void* heap) {
#if BOTW_GUEST_LAYOUT
    (void)heap;
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = nextRandRange(static_cast<f32>(mMinPos->x), static_cast<f32>(mMaxPos->x));
    pos->y = nextRandRange(static_cast<f32>(mMinPos->y), static_cast<f32>(mMaxPos->y));
    pos->z = nextRandRange(static_cast<f32>(mMinPos->z), static_cast<f32>(mMaxPos->z));

    botw::GuestLocal<sead::Vector3f> rot;
    rot->x = nextRandRange(static_cast<f32>(mMinRot->x), static_cast<f32>(mMaxRot->x));
    rot->y = nextRandRange(static_cast<f32>(mMinRot->y), static_cast<f32>(mMaxRot->y));
    rot->z = nextRandRange(static_cast<f32>(mMinRot->z), static_cast<f32>(mMaxRot->z));

    botw::abi::call<void>(0x03124a4cu, &mBoneOffsetNode, &mBoneNameParam);
    botw::abi::call<void>(0x02000afcu, &mOffsetMtx, rot.ptr(), pos.ptr());
    return true;
#else
    (void)heap;
    return false;
#endif
}

void SetLocalBoneOffsetRandom::destroy(SetLocalBoneOffsetRandom* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    if (botw::host_to_guest(&self->mBoneOffsetNode) != 0u)
        botw::abi::call<void>(0x039883bcu, &self->mBoneName, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SetLocalBoneOffsetRandom::enter() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x0379888cu, static_cast<void*>(mActor), &mBoneOffsetNode, 0);
#endif
}

void SetLocalBoneOffsetRandom::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x037988acu, static_cast<void*>(mActor), &mBoneOffsetNode);
#endif
}

BOTW_EXPORT(0x029d7aec, &SetLocalBoneOffsetRandom::destroy);
BOTW_EXPORT(0x029d7b48, &SetLocalBoneOffsetRandom::init_);
BOTW_EXPORT(0x029d7d70, &SetLocalBoneOffsetRandom::enter);
BOTW_EXPORT(0x029d7d88, &SetLocalBoneOffsetRandom::leave);

} // namespace uking::behavior
