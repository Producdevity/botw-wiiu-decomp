// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurnIgnite.h"

#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

inline f32 turnIgniteInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est) * half;
    return -std::fmaf(est_sq, x, -three) * half_est;
}

} // namespace

bool TurnIgnite::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad60u, 0x1048ad5cu, 0x100b4f84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a98cu, 0x1048a988u, 0x100b4f74u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100b4f64u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100b4f54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b4f44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b4f34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b4f24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b4f14u>>(type);
}

bool TurnIgnite::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023fd8f0u, this, heap);
}

void TurnIgnite::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x023fd8f8u, this, params);
    void* actor = detail::ptrOf(mActor);
    void* phys = botw::abi::call<void*>(0x037966a8u, actor);
    if (phys == nullptr)
        return;

    const f32 half = detail::readGlobal<f32>(0x100b4f94u);
    const f32 three = detail::readGlobal<f32>(0x100b4f98u);
    const f32 zero = detail::readGlobal<f32>(0x100b4f9cu);

    botw::GuestLocal<sead::Vector3f> up;
    const f32 gx = -detail::readField<f32>(phys, 0x40);
    const f32 gy = -detail::readField<f32>(phys, 0x44);
    const f32 gz = -detail::readField<f32>(phys, 0x48);
    up->x = gx;
    up->y = gy;
    up->z = gz;
    const f32 up_sq = std::fmaf(gz, gz, std::fmaf(gx, gx, gy * gy));
    f32 up_len = up_sq;
    if (up_sq > zero) {
        const f32 inv = turnIgniteInvSqrt(up_sq, half, three);
        up->x = gx * inv;
        up->y = gy * inv;
        up->z = gz * inv;
        up_len = up_sq * inv;
    }
    if (up_len < detail::readGlobal<f32>(0x100b4fa0u))
        std::memcpy(up.ptr(), detail::globalPtr(0x10549de8u), sizeof(sead::Vector3f));

    void* cur_actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> vel_proj;
    std::memcpy(vel_proj.ptr(), detail::fieldPtr(cur_actor, 0x25c), sizeof(sead::Vector3f));
    botw::abi::call<void>(0x037cfcc4u, vel_proj.ptr(), vel_proj.ptr(), up.ptr());

    const f32 vx = static_cast<f32>(vel_proj->x);
    const f32 vy = static_cast<f32>(vel_proj->y);
    const f32 vz = static_cast<f32>(vel_proj->z);
    const f32 vel_sq = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
    f32 vel_len = vel_sq;
    if (vel_sq > zero) {
        const f32 inv = turnIgniteInvSqrt(vel_sq, half, three);
        vel_proj->x = vx * inv;
        vel_proj->y = vy * inv;
        vel_proj->z = vz * inv;
        vel_len = vel_sq * inv;
    }
    detail::writeField<f32>(this, 0x78, vel_len);
    detail::writeField<f32>(this, 0x7c, vel_len);
    botw::abi::call<void>(0x02b63230u, phys, vel_proj.ptr());

    void* actor_ang = detail::ptrOf(mActor);
    const f32 ang_vel_len = botw::abi::call<f32>(0x03c6fcf0u, detail::fieldPtr(actor_ang, 0x268));
    detail::writeField<f32>(this, 0x48, ang_vel_len);
    detail::writeField<f32>(this, 0x4c, ang_vel_len);
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x54), detail::ptrOf(mActor));

    void* actor_pos_src = detail::ptrOf(mActor);
    void* tgt_ptr = detail::ptrOf(mTargetPos_d);
    botw::GuestLocal<sead::Vector3f> target_dir;
    target_dir->x =
        detail::readField<f32>(tgt_ptr, 0x0) - detail::readField<f32>(actor_pos_src, 0x204);
    target_dir->y =
        detail::readField<f32>(tgt_ptr, 0x4) - detail::readField<f32>(actor_pos_src, 0x214);
    target_dir->z =
        detail::readField<f32>(tgt_ptr, 0x8) - detail::readField<f32>(actor_pos_src, 0x224);
    botw::abi::call<void>(0x037cfcc4u, target_dir.ptr(), target_dir.ptr(), up.ptr());

    const f32 tx = static_cast<f32>(target_dir->x);
    const f32 ty = static_cast<f32>(target_dir->y);
    const f32 tz = static_cast<f32>(target_dir->z);
    const f32 tgt_sq = std::fmaf(tz, tz, std::fmaf(tx, tx, ty * ty));
    if (tgt_sq > zero) {
        const f32 inv = turnIgniteInvSqrt(tgt_sq, half, three);
        target_dir->x = tx * inv;
        target_dir->y = ty * inv;
        target_dir->z = tz * inv;
    }

    void* actor_front_src = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> front_dir;
    front_dir->x = detail::readField<f32>(actor_front_src, 0x200);
    front_dir->y = detail::readField<f32>(actor_front_src, 0x210);
    front_dir->z = detail::readField<f32>(actor_front_src, 0x220);
    botw::abi::call<void>(0x037cfcc4u, front_dir.ptr(), front_dir.ptr(), up.ptr());

    const f32 fx = static_cast<f32>(front_dir->x);
    const f32 fy = static_cast<f32>(front_dir->y);
    const f32 fz = static_cast<f32>(front_dir->z);
    const f32 front_sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
    if (front_sq > zero) {
        const f32 inv = turnIgniteInvSqrt(front_sq, half, three);
        front_dir->x = fx * inv;
        front_dir->y = fy * inv;
        front_dir->z = fz * inv;
    }

    botw::GuestLocal<sead::Vector3f> rot_axis;
    botw::GuestLocal<be<f32>> rot_angle;
    botw::abi::call<void>(0x037cd9b8u, rot_axis.ptr(), rot_angle.ptr(), front_dir.ptr(),
                          target_dir.ptr(), detail::globalPtr(0x10549de8u));

    const f32 deg = (static_cast<f32>(*rot_angle) * detail::readGlobal<f32>(0x100b4fa4u)) *
                    static_cast<f32>(rot_axis->y);
    void* as_list = detail::readPtr(detail::ptrOf(mActor), 0x394);
    botw::abi::call<void>(0x03713060u, as_list, 9u, 0u, deg);
    mFlags.set(Flag_Changeable);
}

void TurnIgnite::leave_() { botw::abi::tail_call<void>(0x023fd984u, this); }

void TurnIgnite::loadParams_() {
    botw::abi::call<void>(0x023fd988u, this);
    getStaticParam(&mRotSpd_s, "RotSpd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool TurnIgnite::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x0243a880, &TurnIgnite::isFinished);
BOTW_EXPORT(0x0243a438, &TurnIgnite::loadParams_);
BOTW_EXPORT(0x02439d60, &TurnIgnite::init_);
BOTW_EXPORT(0x02439d64, &TurnIgnite::enter_);
BOTW_EXPORT(0x0243a434, &TurnIgnite::leave_);
BOTW_EXPORT(0x0243a8d0, &TurnIgnite::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
