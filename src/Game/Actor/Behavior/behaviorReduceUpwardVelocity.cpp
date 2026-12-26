// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorReduceUpwardVelocity.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

namespace {

struct RigidBodyView {
    BOTW_PAD(0x00, 0x4c);
    sead::Vector3f mGravity;
};
BOTW_CHECK_OFFSET(RigidBodyView, mGravity, 0x4c);

constexpr u32 kMotionTypeDynamic = 1u;

} // namespace

void ReduceUpwardVelocity::calc() {
    auto* body = botw::abi::call<RigidBodyView*>(0x037966a8u, actorView(mActor));
    if (body == nullptr || botw::abi::call<u32>(0x0344a464u, body) != kMotionTypeDynamic)
        return;

    botw::GuestLocal<sead::Vector3f> velocity;
    botw::abi::call<void>(0x0344a890u, body, velocity.ptr());
    const f32 velocity_y = velocity->y;
    const f32 upward = velocity_y >= 0.0f ? velocity_y : 0.0f;
    const f32 min_down = *mMinDownImpulse_s;
    const f32 scale =
        (upward - min_down >= 0.0f ? upward : min_down) * static_cast<f32>(*mImpulseScale_s);

    const f32 mass = botw::abi::call<f32>(0x0344b76cu, body);
    botw::GuestLocal<sead::Vector3f> impulse;
    impulse->x = static_cast<f32>(body->mGravity.x) * mass * scale;
    impulse->y = static_cast<f32>(body->mGravity.y) * mass * scale;
    impulse->z = static_cast<f32>(body->mGravity.z) * mass * scale;
    botw::abi::call<void>(0x0344b794u, body, impulse.ptr());
}

BOTW_EXPORT(0x029d02dc, &ReduceUpwardVelocity::calc);

} // namespace uking::behavior
