// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKeepPosInWater.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct WaterMat34 {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(WaterMat34, 0x30);

f32 invSqrt(f32 x) {
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estimate_squared = static_cast<f32>(estimate * estimate);
    const f32 half_estimate = static_cast<f32>(estimate * 0.5);
    return -std::fmaf(estimate_squared, x, -3.0f) * half_estimate;
}

} // namespace

bool KeepPosInWater::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489800u, 0x104897fcu, 0x10074ba4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x10074b94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10074b84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10074b74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10074b64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10074b54u>>(type);
}

bool KeepPosInWater::init_(sead::Heap* heap) { return true; }

void KeepPosInWater::calc_() {
    botw::abi::call<void>(0x024469e8u, this);
    void* actor = detail::ptrOf(mActor);
    void* sub = botw::abi::call<void*>(0x037966a8u, actor);
    if (!sub) {
        setFailed();
        return;
    }

    botw::GuestLocal<sead::Vector3f> gravity;
    botw::abi::call<void>(0x02b6659cu, gravity.ptr(), actor);

    botw::GuestLocal<WaterMat34> mtx;
    botw::abi::call<void>(0x0344e6bcu, sub, mtx.ptr());

    botw::GuestLocal<sead::Vector3f> stream_vel;
    botw::abi::call<void>(0x0344a890u, sub, stream_vel.ptr());

    f32 vx = stream_vel->x;
    f32 vy = stream_vel->y;
    f32 vz = stream_vel->z;
    const f32 sq_len = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
    if (sq_len > 0.0f) {
        const f32 inv_len = invSqrt(sq_len);
        vx *= inv_len;
        vy *= inv_len;
        vz *= inv_len;
    }

    const f32 dot =
        std::fmaf(static_cast<f32>(mtx->m[2][2]), vz,
                  static_cast<f32>(mtx->m[0][2]) * vx + static_cast<f32>(mtx->m[1][2]) * vy);
    f32 rate = (dot + 1.0f) * 0.5f;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    botw::abi::call<void>(0x02b73a54u, sub, rate);

    actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> out_front;
    detail::writeField<u32>(out_front.ptr(), 0x0, detail::readField<u32>(actor, 0x200));
    detail::writeField<u32>(out_front.ptr(), 0x4, detail::readField<u32>(actor, 0x210));
    detail::writeField<u32>(out_front.ptr(), 0x8, detail::readField<u32>(actor, 0x220));

    f32 dx = detail::readField<f32>(sub, 0x14c);
    f32 dy = detail::readField<f32>(sub, 0x150);
    f32 dz = detail::readField<f32>(sub, 0x154);
    f32 speed = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (speed > 0.0f) {
        const f32 inv_len = invSqrt(speed);
        dx *= inv_len;
        dy *= inv_len;
        dz *= inv_len;
        speed *= inv_len;
    }

    if (detail::readField<u8>(actor, 0x437) != 0 &&
        speed > detail::readField<f32>(detail::ptrOf(mForceTurnLimitSpeedStream_s), 0x0)) {
        botw::GuestLocal<sead::Vector3f> neg_dir;
        neg_dir->x = -dx;
        neg_dir->y = -dy;
        neg_dir->z = -dz;
        const f32 front_rate = detail::readField<f32>(detail::ptrOf(mChaceFrontRate_s), 0x0);
        const f32 ang_speed_max = detail::readField<f32>(detail::ptrOf(mChaceAngSpeedMax_s), 0x0);
        const f32 min_step = detail::readGlobal<f32>(0x10074bc8u);
        botw::abi::call<void>(0x037cdb00u, out_front.ptr(), neg_dir.ptr(), front_rate,
                              ang_speed_max, min_step);

        const f32 fx = out_front->x;
        const f32 fy = out_front->y;
        const f32 fz = out_front->z;
        const f32 sq_front = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
        if (sq_front > 0.0f) {
            const f32 inv_front = invSqrt(sq_front);
            out_front->x = fx * inv_front;
            out_front->y = fy * inv_front;
            out_front->z = fz * inv_front;
        }
    }

    botw::abi::call<void>(0x0344b2bcu, sub, out_front.ptr());
}

void KeepPosInWater::leave_() { botw::abi::tail_call<void>(0x023fec98u, this); }

void KeepPosInWater::loadParams_() {
    botw::abi::call<void>(0x024468d0u, this); // base::loadParams_
    getStaticParam(&mForceTurnLimitSpeedStream_s, "ForceTurnLimitSpeedStream");
    getStaticParam(&mChaceFrontRate_s, "ChaceFrontRate");
    getStaticParam(&mChaceAngSpeedMax_s, "ChaceAngSpeedMax");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

void KeepPosInWater::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0244694cu, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 != 0) {
        botw::abi::call<void>(0x03448b44u, res_1, 0.0f);
        detail::vcallAt<void>(&mASKeyName_s, 0x4, 0x1c);
        u32 val_2 = detail::readField<u32>(this, 0x38);
        botw::abi::call<void>(0x037946f0u, this, val_2, 1u, 0u, 0u, -1.0f);
        return;
    }
    detail::setFailed(this);
}

BOTW_EXPORT(0x022c24e4, &KeepPosInWater::enter_);
BOTW_EXPORT(0x022c257c, &KeepPosInWater::calc_);
BOTW_EXPORT(0x022c2b58, &KeepPosInWater::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022c2488, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022c24dc, &KeepPosInWater::init_);
BOTW_EXPORT(0x022c29a4, &KeepPosInWater::leave_);
BOTW_EXPORT(0x022c29a8, &KeepPosInWater::loadParams_);

} // namespace uking::action
