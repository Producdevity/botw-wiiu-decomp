// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalPlayASAndKeepOnGround.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

f32 invSqrtAnimalKeepGround(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

} // namespace

void AnimalPlayASAndKeepOnGround::loadParams_() {
    botw::abi::call<void>(0x02357398u, this); // base::loadParams_
    getStaticParam(&mDownImpulseScale_s, "DownImpulseScale");
    getStaticParam(&mIsUseDownImpulse_s, "IsUseDownImpulse");
    getAITreeVariable(&mIsChangeableStateFreeFall_a, "IsChangeableStateFreeFall");
}

bool AnimalPlayASAndKeepOnGround::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874d4u, 0x104874d0u, 0x100182a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487364u, 0x10487368u, 0x10018298u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x10018288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10018278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10018268u>>(type);
}

bool AnimalPlayASAndKeepOnGround::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023572e4u, this, heap);
}

void AnimalPlayASAndKeepOnGround::calc_() {
    botw::abi::call<void>(0x023572ecu, this);

    void* sub = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (sub == nullptr) {
        setFailed();
        return;
    }

    if (detail::readField<u8>(detail::ptrOf(mIsUseDownImpulse_s), 0x0) == 0u) {
        return;
    }

    if (botw::abi::call<u32>(0x0344a464u, sub) != 1u) {
        const u32 default_timer = detail::readGlobal<u32>(0x100182bcu);
        const u32 default_neg = detail::readGlobal<u32>(0x100182c0u);
        detail::writeField<u32>(this, 0x40, default_timer);
        detail::writeField<u32>(this, 0x48, default_neg);
        detail::writeField<u32>(this, 0x44, default_timer);
        return;
    }

    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x40));
    const f32 timer = detail::readField<f32>(this, 0x40);
    const f32 threshold = detail::readGlobal<f32>(0x100182c4u);
    const f32 zero_thresh = detail::readGlobal<f32>(0x100182b8u);

    if (timer > threshold) {
        botw::GuestLocal<sead::Vector3f> vel{};
        botw::abi::call<void>(0x0344a890u, sub, vel.ptr());

        const f32 vy = static_cast<f32>(vel->y);
        const f32 clamped_y = (vy >= 0.0f) ? vy : zero_thresh;
        const f32 down_scale = detail::readField<f32>(detail::ptrOf(mDownImpulseScale_s), 0x0);
        const f32 imp_scale = ((clamped_y - down_scale) >= 0.0f) ? clamped_y : down_scale;

        const f32 weight = botw::abi::call<f32>(0x0344b76cu, sub);
        botw::GuestLocal<sead::Vector3f> impulse{};
        impulse->x = (detail::readField<f32>(sub, 0x4c) * weight) * imp_scale;
        impulse->y = (detail::readField<f32>(sub, 0x50) * weight) * imp_scale;
        impulse->z = (detail::readField<f32>(sub, 0x54) * weight) * imp_scale;
        botw::abi::call<void>(0x0344b794u, sub, impulse.ptr());
        return;
    }

    botw::GuestLocal<sead::Vector3f> vel{};
    botw::abi::call<void>(0x0344a890u, sub, vel.ptr());

    const f32 dot = std::fmaf(static_cast<f32>(vel->z), detail::readField<f32>(sub, 0x54),
                              static_cast<f32>(vel->x) * detail::readField<f32>(sub, 0x4c) +
                                  static_cast<f32>(vel->y) * detail::readField<f32>(sub, 0x50));
    if (!(dot < zero_thresh)) {
        return;
    }

    botw::GuestLocal<sead::Vector3f> cur_vel{};
    botw::abi::call<void>(0x0344a890u, sub, cur_vel.ptr());

    f32 nx = -static_cast<f32>(cur_vel->x);
    f32 ny = -static_cast<f32>(cur_vel->y);
    f32 nz = -static_cast<f32>(cur_vel->z);
    const f32 sq_len = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
    f32 len = sq_len;
    if (sq_len > zero_thresh) {
        const f32 inv = invSqrtAnimalKeepGround(sq_len, detail::readGlobal<f32>(0x100182c8u),
                                                detail::readGlobal<f32>(0x100182ccu));
        len = sq_len * inv;
        nz *= inv;
        nx *= inv;
        ny *= inv;
    }

    const f32 weight = botw::abi::call<f32>(0x0344b76cu, sub);
    const f32 impulse_scale = detail::readGlobal<f32>(0x100182d0u);
    botw::GuestLocal<sead::Vector3f> impulse{};
    impulse->x = ((nx * weight) * len) * impulse_scale;
    impulse->y = ((ny * weight) * len) * impulse_scale;
    impulse->z = ((nz * weight) * len) * impulse_scale;
    botw::abi::call<void>(0x0344b794u, sub, impulse.ptr());
}

BOTW_EXPORT(0x020c83e4, &AnimalPlayASAndKeepOnGround::init_);
BOTW_EXPORT(0x020c843c, &AnimalPlayASAndKeepOnGround::calc_);
BOTW_EXPORT(0x020c88b4, &AnimalPlayASAndKeepOnGround::loadParams_);

BOTW_EXPORT(0x020c8390, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357290u>);
BOTW_EXPORT(0x020c8a44, &AnimalPlayASAndKeepOnGround::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
