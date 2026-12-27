// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackSwim.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

f32 backSwimInvSqrt(f32 x, f32 three, f32 half) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

f32 negateFloatBits(u32 bits) { return std::bit_cast<f32>(bits ^ 0x80000000u); }

std::array<u32, 3> computeBackSwimUp(const void* water_ctrl, f32 zero, f32 three, f32 half,
                                     f32 eps) {
    const f32 ux = negateFloatBits(detail::readField<u32>(water_ctrl, 0x40));
    const f32 uy = negateFloatBits(detail::readField<u32>(water_ctrl, 0x44));
    const f32 uz = negateFloatBits(detail::readField<u32>(water_ctrl, 0x48));
    const f32 sq_len = std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy));

    f32 rx = ux;
    f32 ry = uy;
    f32 rz = uz;
    f32 len = sq_len;
    if (sq_len > zero) {
        const f32 inv = backSwimInvSqrt(sq_len, three, half);
        rx = ux * inv;
        ry = uy * inv;
        rz = uz * inv;
        len = sq_len * inv;
    }

    if (len < eps) {
        return {detail::readGlobal<u32>(0x10549de8u), detail::readGlobal<u32>(0x10549decu),
                detail::readGlobal<u32>(0x10549df0u)};
    }
    return {std::bit_cast<u32>(rx), std::bit_cast<u32>(ry), std::bit_cast<u32>(rz)};
}

void writeVec3Bits(void* dst, const std::array<u32, 3>& bits) {
    detail::writeField<u32>(dst, 0x0, bits[0]);
    detail::writeField<u32>(dst, 0x4, bits[1]);
    detail::writeField<u32>(dst, 0x8, bits[2]);
}

} // namespace

bool BackSwim::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487838u, 0x10487834u, 0x100209d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100209c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100209b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100209a8u>>(type);
}

bool BackSwim::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0245ca08u, this, heap);
}
void BackSwim::leave_() { botw::abi::tail_call<void>(0x0245cc48u, this); }

void BackSwim::calc_() {
    botw::abi::call<void>(0x0245cc44u, this);
    void* actor = detail::ptrOf(mActor);
    void* water_ctrl = botw::abi::call<void*>(0x037966a8u, actor);
    if (water_ctrl == nullptr || (detail::readBool(*detail::ptrOf(mIsCheckCliff_s)) &&
                                  botw::abi::call<s32>(0x020fdd08u, this) != 0)) {
        detail::setFailed(this);
        return;
    }

    const f32 zero = detail::readGlobal<f32>(0x100209e8u);
    const f32 three = detail::readGlobal<f32>(0x10020a04u);
    const f32 half = detail::readGlobal<f32>(0x10020a00u);
    const f32 eps = detail::readGlobal<f32>(0x10020a1cu);

    const std::array<u32, 3> up_bits = computeBackSwimUp(water_ctrl, zero, three, half, eps);
    botw::GuestLocal<std::array<be<u32>, 3>> up_plane{};
    writeVec3Bits(up_plane.ptr(), up_bits);

    actor = detail::ptrOf(mActor);
    const void* target_pos = detail::ptrOf(mTargetPos_d);
    botw::GuestLocal<std::array<be<f32>, 3>> diff{};
    detail::writeField<f32>(diff.ptr(), 0x0,
                            detail::readField<f32>(actor, 0x204) -
                                detail::readField<f32>(target_pos, 0x0));
    detail::writeField<f32>(diff.ptr(), 0x4,
                            detail::readField<f32>(actor, 0x214) -
                                detail::readField<f32>(target_pos, 0x4));
    detail::writeField<f32>(diff.ptr(), 0x8,
                            detail::readField<f32>(actor, 0x224) -
                                detail::readField<f32>(target_pos, 0x8));
    botw::abi::call<void>(0x037cfcc4u, diff.ptr(), diff.ptr(), up_plane.ptr());

    const f32 dx = detail::readField<f32>(diff.ptr(), 0x0);
    const f32 dy = detail::readField<f32>(diff.ptr(), 0x4);
    const f32 dz = detail::readField<f32>(diff.ptr(), 0x8);
    const f32 diff_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    f32 diff_len = diff_sq;
    if (diff_sq > zero) {
        const f32 inv = backSwimInvSqrt(diff_sq, three, half);
        detail::writeField<f32>(diff.ptr(), 0x0, dx * inv);
        detail::writeField<f32>(diff.ptr(), 0x4, dy * inv);
        detail::writeField<f32>(diff.ptr(), 0x8, dz * inv);
        diff_len = diff_sq * inv;
    }

    botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x70), detail::ptrOf(mActor));
    const s32 weapon_idx = static_cast<s32>(*detail::ptrOf(mWeaponIdx_s));
    const f32 weapon_dist = botw::abi::call<f32>(0x02b6bce4u, detail::ptrOf(mActor), weapon_idx);
    const f32 finish_dist = static_cast<f32>(*detail::ptrOf(mFinishDist_s)) + weapon_dist;
    if (diff_len > finish_dist && !(detail::readField<f32>(this, 0x94) > eps)) {
        detail::setFinished(this);
        return;
    }

    if (botw::abi::call<s32>(0x02c1b5c4u, detail::ptrOf(mActor), 0u) == 0) {
        const u32 c_a20 = detail::readGlobal<u32>(0x10020a20u);
        const u32 c_9f8 = detail::readGlobal<u32>(0x100209f8u);
        detail::writeField<u32>(this, 0xa0, c_a20);
        detail::writeField<u32>(this, 0xa8, c_9f8);
        detail::writeField<u32>(this, 0xa4, c_a20);
    } else {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0xa0));
        if (!(detail::readField<f32>(this, 0xa0) > eps)) {
            detail::setFailed(this);
        }
    }
    if (detail::readField<f32>(this, 0x94) > eps) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x94));
    }

    const void* rot_spd_ptr = detail::ptrOf(mRotSpd_s);
    const f32 rot_spd = detail::readField<f32>(rot_spd_ptr, 0x0);
    const f32 c_a24 = detail::readGlobal<f32>(0x10020a24u);
    const f32 c_a28 = detail::readGlobal<f32>(0x10020a28u);
    const f32 c_a2c = detail::readGlobal<f32>(0x10020a2cu);
    botw::abi::call<void>(0x0379440cu, detail::fieldPtr(this, 0x64), rot_spd_ptr, c_a2c,
                          rot_spd * c_a24, rot_spd * c_a28);

    actor = detail::ptrOf(mActor);
    botw::GuestLocal<std::array<be<u32>, 3>> front{};
    detail::writeField<u32>(front.ptr(), 0x0, detail::readField<u32>(actor, 0x200));
    detail::writeField<u32>(front.ptr(), 0x4, detail::readField<u32>(actor, 0x210));
    detail::writeField<u32>(front.ptr(), 0x8, detail::readField<u32>(actor, 0x220));

    const std::array<u32, 3> up2_bits = computeBackSwimUp(water_ctrl, zero, three, half, eps);
    botw::GuestLocal<std::array<be<u32>, 3>> up2_plane{};
    writeVec3Bits(up2_plane.ptr(), up2_bits);
    const u32 proj_ret =
        botw::abi::call<u32>(0x037cfcc4u, front.ptr(), front.ptr(), up2_plane.ptr());

    f32 fx = detail::readField<f32>(front.ptr(), 0x0);
    f32 fy = detail::readField<f32>(front.ptr(), 0x4);
    f32 fz = detail::readField<f32>(front.ptr(), 0x8);
    const f32 front_sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
    if (front_sq > zero) {
        const f32 inv = backSwimInvSqrt(front_sq, three, half);
        fx = fx * inv;
        fy = fy * inv;
        fz = fz * inv;
        detail::writeField<f32>(front.ptr(), 0x0, fx);
        detail::writeField<f32>(front.ptr(), 0x4, fy);
        detail::writeField<f32>(front.ptr(), 0x8, fz);
    }

    const f32 ndx = negateFloatBits(detail::readField<u32>(diff.ptr(), 0x0));
    const f32 ndy = negateFloatBits(detail::readField<u32>(diff.ptr(), 0x4));
    const f32 ndz = negateFloatBits(detail::readField<u32>(diff.ptr(), 0x8));
    const f32 dot_xy = (fx * ndx) + (fy * ndy);
    const f32 dot = std::fmaf(fz, ndz, dot_xy);
    const f32 cos_limit =
        botw::abi::call<f32>(0x0205495cu, proj_ret, detail::readGlobal<f32>(0x10020a30u));

    botw::GuestLocal<std::array<be<u32>, 3>> neg_dir{};
    detail::writeField<u32>(neg_dir.ptr(), 0x0,
                            detail::readField<u32>(diff.ptr(), 0x0) ^ 0x80000000u);
    detail::writeField<u32>(neg_dir.ptr(), 0x4,
                            detail::readField<u32>(diff.ptr(), 0x4) ^ 0x80000000u);
    detail::writeField<u32>(neg_dir.ptr(), 0x8,
                            detail::readField<u32>(diff.ptr(), 0x8) ^ 0x80000000u);

    const std::array<u32, 3> up3_bits = computeBackSwimUp(water_ctrl, zero, three, half, eps);
    botw::GuestLocal<std::array<be<u32>, 3>> up3_plane{};
    writeVec3Bits(up3_plane.ptr(), up3_bits);

    const f32 cur_rot_spd = static_cast<f32>(*detail::ptrOf(mRotSpd_s));
    const f32 cur_rot_add = static_cast<f32>(*detail::ptrOf(mRotAddRatio_s));
    if (dot < cos_limit) {
        const f32 c_a3c = detail::readGlobal<f32>(0x10020a3cu);
        botw::abi::call<void>(0x02b7fe28u, detail::fieldPtr(this, 0x70), neg_dir.ptr(),
                              up3_plane.ptr(), 1u, cur_rot_add, cur_rot_spd, cur_rot_spd * c_a3c);
        botw::GuestLocal<be<f32>> scaled_speed(static_cast<f32>(*detail::ptrOf(mSpeed_s)) *
                                               static_cast<f32>(*detail::ptrOf(mDecelRatio_s)));
        botw::abi::call<void>(0x037941f0u, detail::fieldPtr(this, 0x58), scaled_speed.ptr(),
                              detail::readGlobal<f32>(0x10020a34u));
        botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x58));
    } else {
        const f32 c_a34 = detail::readGlobal<f32>(0x10020a34u);
        botw::abi::call<void>(0x02b7fe28u, detail::fieldPtr(this, 0x70), neg_dir.ptr(),
                              up3_plane.ptr(), 1u, cur_rot_add, cur_rot_spd, cur_rot_spd * c_a34);
        botw::abi::call<void>(0x037941f0u, detail::fieldPtr(this, 0x58), detail::ptrOf(mSpeed_s),
                              detail::readGlobal<f32>(0x10020a38u));
        botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x58));
    }

    actor = detail::ptrOf(mActor);
    const f32 cur_speed = detail::readField<f32>(this, 0x58);
    const f32 move_scale = -(cur_speed * detail::readGlobal<f32>(0x10020a08u));
    const f32 move_x = detail::readField<f32>(actor, 0x200) * move_scale;
    const f32 move_z = detail::readField<f32>(actor, 0x220) * move_scale;
    botw::GuestLocal<std::array<be<u32>, 3>> vel{};
    detail::writeField<f32>(vel.ptr(), 0x0, move_x);
    detail::writeField<u32>(vel.ptr(), 0x4, detail::readField<u32>(this, 0x28));
    detail::writeField<f32>(vel.ptr(), 0x8, move_z);
    botw::abi::call<void>(0x0344ae90u, water_ctrl, vel.ptr());
    botw::abi::call<void>(0x02b81480u, detail::fieldPtr(this, 0x70), water_ctrl);
}

void BackSwim::loadParams_() {
    botw::abi::call<void>(0x0245cc9cu, this);
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mRotAddRatio_s, "RotAddRatio");
    getStaticParam(&mFinishDist_s, "FinishDist");
    getStaticParam(&mDecelRatio_s, "DecelRatio");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsCheckCliff_s, "IsCheckCliff");
}

BOTW_EXPORT(0x020fdfac, &BackSwim::calc_);
BOTW_EXPORT(0x020fe9a4, &BackSwim::loadParams_);
BOTW_EXPORT(0x020fdaac, &BackSwim::init_);
BOTW_EXPORT(0x020fe9a0, &BackSwim::leave_);
BOTW_EXPORT(0x020feec0, &BackSwim::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
