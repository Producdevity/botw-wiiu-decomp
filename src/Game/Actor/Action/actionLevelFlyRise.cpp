// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLevelFlyRise.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

f32 invSqrtStep(f32 sq_len, f32 half, f32 three) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(sq_len));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 est_half = static_cast<f32>(est * static_cast<f64>(half));
    const f32 nr = -std::fmaf(est_sq, sq_len, -three);
    return nr * est_half;
}

} // namespace

void LevelFlyRise::loadParams_() {
    getStaticParam(&mHeight_s, "Height");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mASName_s, "ASName");
}

bool LevelFlyRise::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489970u, 0x1048996cu, 0x1007958cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007957cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007956cu>>(type);
}

void LevelFlyRise::calc_() {
    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> pos;
    detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
    const f32 pos_y = detail::readField<f32>(actor, 0x214);
    detail::writeField<f32>(pos.ptr(), 0x4, pos_y);
    detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));

    const f32 rem_dist = botw::abi::call<f32>(0x022e3a20u, this, pos.ptr());
    const f32 zero_f = detail::readGlobal<f32>(0x1007959cu);
    if (!(rem_dist > zero_f)) {
        setFinished();
        return;
    }

    const f32 dy = pos_y - static_cast<f32>(mPrevY);
    const f32 min_dy = detail::readGlobal<f32>(0x100795b4u);
    const f32 eps_f = detail::readGlobal<f32>(0x100795b0u);
    const f32 max_dy = detail::readGlobal<f32>(0x100795b8u);

    if (min_dy > dy || dy > max_dy) {
        mPrevY = pos_y;
        const u32 reset_bits = detail::readGlobal<u32>(0x100795a0u);
        detail::writeField<u32>(this, 0x68, reset_bits);
        detail::writeField<u32>(this, 0x64, reset_bits);
    } else {
        if (!(static_cast<f32>(mRiseTimer) > eps_f)) {
            setFailed();
            return;
        }
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x64));
    }

    const f32 speed_scale = detail::readGlobal<f32>(0x100795bcu);
    const f32 speed_param = detail::readField<f32>(detail::ptrOf(mSpeed_s), 0x0);
    botw::abi::call<void>(0x037945e8u, mSpeedCtrl, detail::ptrOf(mSpeed_s),
                          speed_param * speed_scale);
    botw::abi::call<void>(0x03793fccu, mSpeedCtrl);

    void* body = botw::abi::call<void*>(0x037966a8u, actor);
    if (body == nullptr)
        return;

    botw::GuestLocal<sead::Vector3f> vel_raw;
    botw::abi::call<void>(0x0344a890u, body, vel_raw.ptr());

    const f32 vx = static_cast<f32>(vel_raw->x);
    const f32 vz = static_cast<f32>(vel_raw->z);
    const f32 sq_xz = std::fmaf(vx, vx, vz * vz);
    const f32 half = detail::readGlobal<f32>(0x100795a8u);
    const f32 three = detail::readGlobal<f32>(0x100795acu);

    f32 speed_xz = zero_f * sq_xz;
    if (sq_xz > zero_f) {
        speed_xz = invSqrtStep(sq_xz, half, three) * sq_xz;
    }
    if (speed_xz > zero_f) {
        botw::GuestLocal<sead::Vector3f> zero_neg;
        zero_neg->x = -detail::readGlobal<f32>(0x10549de8u);
        zero_neg->y = -detail::readGlobal<f32>(0x10549decu);
        zero_neg->z = -detail::readGlobal<f32>(0x10549df0u);
        botw::abi::call<void>(0x02b73c60u, body, zero_neg.ptr(),
                              detail::readField<f32>(detail::ptrOf(mPosReduceRatio_s), 0x0));
    }

    botw::GuestLocal<sead::Vector3f> move_dir;
    botw::abi::call<void>(0x022e3a54u, this, move_dir.ptr());
    const f32 cur_speed = detail::readField<f32>(this, 0x28);
    botw::GuestLocal<sead::Vector3f> scaled_vel;
    scaled_vel->x = static_cast<f32>(move_dir->x) * cur_speed;
    scaled_vel->y = static_cast<f32>(move_dir->y) * cur_speed;
    scaled_vel->z = static_cast<f32>(move_dir->z) * cur_speed;
    botw::abi::call<void>(0x02b738c8u, body, scaled_vel.ptr());

    botw::GuestLocal<sead::Vector3f> front;
    const f32 fx = detail::readField<f32>(actor, 0x200);
    const f32 fz = detail::readField<f32>(actor, 0x220);
    front->x = fx;
    front->y = zero_f;
    front->z = fz;
    const f32 sq_front_xz = std::fmaf(fx, fx, fz * fz);
    if (sq_front_xz > zero_f) {
        const f32 inv_front = invSqrtStep(sq_front_xz, half, three);
        front->x = fx * inv_front;
        front->y = zero_f * inv_front;
        front->z = fz * inv_front;
    }

    botw::GuestLocal<sead::Vector3f> up_dir;
    const f32 grav_x = -detail::readField<f32>(body, 0x40);
    const f32 grav_y = -detail::readField<f32>(body, 0x44);
    const f32 grav_z = -detail::readField<f32>(body, 0x48);
    up_dir->x = grav_x;
    up_dir->y = grav_y;
    up_dir->z = grav_z;
    f32 grav_len = std::fmaf(grav_z, grav_z, std::fmaf(grav_x, grav_x, grav_y * grav_y));
    if (grav_len > zero_f) {
        const f32 inv_grav = invSqrtStep(grav_len, half, three);
        up_dir->x = grav_x * inv_grav;
        up_dir->y = grav_y * inv_grav;
        up_dir->z = grav_z * inv_grav;
        grav_len = grav_len * inv_grav;
    }
    if (grav_len < eps_f) {
        detail::writeField<u32>(up_dir.ptr(), 0x0, detail::readGlobal<u32>(0x10549de8u));
        detail::writeField<u32>(up_dir.ptr(), 0x4, detail::readGlobal<u32>(0x10549decu));
        detail::writeField<u32>(up_dir.ptr(), 0x8, detail::readGlobal<u32>(0x10549df0u));
    }

    botw::GuestLocal<sead::Vector3f> up_copy(*up_dir);
    botw::abi::call<void>(0x02b7f8a0u, mTurnCtrl, actor);
    botw::abi::call<void>(0x02b7fe28u, mTurnCtrl, front.ptr(), up_copy.ptr(), 1u,
                          detail::readField<f32>(detail::ptrOf(mRotRatio_s), 0x0),
                          detail::readGlobal<f32>(0x100795c0u), zero_f);
    botw::abi::call<void>(0x02b81480u, mTurnCtrl, body);
}

void LevelFlyRise::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x74), res_1);
}

BOTW_EXPORT(0x022e3c78, &LevelFlyRise::calc_);
BOTW_EXPORT(0x022e4148, &LevelFlyRise::leave_);
BOTW_EXPORT(0x022e4184, &LevelFlyRise::loadParams_);
BOTW_EXPORT(0x022e434c, &LevelFlyRise::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
