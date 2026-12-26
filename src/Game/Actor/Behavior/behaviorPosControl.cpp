// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPosControl.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

void PosControl::calc() {
    auto* actor = actorView(mActor);
    auto* body = detail::ptrOf(actor->mMainBody);
    if (body == nullptr)
        return;

    botw::GuestLocal<std::array<be<f32>, 12>> mtx;
    botw::abi::call<void>(0x037985e0u, actor, mtx.ptr());

    botw::GuestLocal<sead::Vector3f> impulse(
        sead::Vector3f{0.0f, static_cast<f32>(*mImpulse_s), 0.0f});
    botw::abi::call<void>(0x03c6fe08u, mtx.ptr(), impulse.ptr(), impulse.ptr());

    const f32 delta_time = getDeltaTime();
    impulse->x = static_cast<f32>(impulse->x) * delta_time;
    impulse->y = static_cast<f32>(impulse->y) * delta_time;
    impulse->z = static_cast<f32>(impulse->z) * delta_time;

    const f32 mass = botw::abi::call<f32>(0x0348846cu, body);
    impulse->x = static_cast<f32>(impulse->x) * mass;
    impulse->y = static_cast<f32>(impulse->y) * mass;
    impulse->z = static_cast<f32>(impulse->z) * mass;
    botw::abi::call<void>(0x0348ca28u, body, impulse.ptr());
}

BOTW_EXPORT(0x029cfba8, &PosControl::calc);

} // namespace uking::behavior
