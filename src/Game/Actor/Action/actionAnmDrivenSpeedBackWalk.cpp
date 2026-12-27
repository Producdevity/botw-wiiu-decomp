// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmDrivenSpeedBackWalk.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct BackWalkVec3Bits {
    be<u32> x{};
    be<u32> y{};
    be<u32> z{};
};
BOTW_CHECK_SIZE(BackWalkVec3Bits, 0x0c);

u32 backWalkNegF32Bits(u32 bits) { return bits ^ 0x80000000u; }

f32 backWalkInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    return std::fmaf(-est * est, x, three) * (est * half);
}

void backWalkNormalizeUpFromGravity(const void* ctrl, BackWalkVec3Bits& out_up, f32 zero, f32 half,
                                    f32 three, f32 eps) {
    u32 out_x = backWalkNegF32Bits(detail::readField<u32>(ctrl, 0x40));
    u32 out_y = backWalkNegF32Bits(detail::readField<u32>(ctrl, 0x44));
    u32 out_z = backWalkNegF32Bits(detail::readField<u32>(ctrl, 0x48));
    const f32 ux = std::bit_cast<f32>(out_x);
    const f32 uy = std::bit_cast<f32>(out_y);
    const f32 uz = std::bit_cast<f32>(out_z);
    const f32 sq = std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy));
    f32 len = sq;
    if (sq > zero) {
        const f32 inv = backWalkInvSqrt(sq, half, three);
        out_x = std::bit_cast<u32>(ux * inv);
        out_y = std::bit_cast<u32>(uy * inv);
        out_z = std::bit_cast<u32>(uz * inv);
        len = sq * inv;
    }
    if (len < eps) {
        out_up.x = detail::readGlobal<u32>(0x10549de8u);
        out_up.y = detail::readGlobal<u32>(0x10549decu);
        out_up.z = detail::readGlobal<u32>(0x10549df0u);
    } else {
        out_up.x = out_x;
        out_up.y = out_y;
        out_up.z = out_z;
    }
}

f32 backWalkReadDeltaTime() {
    void* time_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x020077c4u);
    const u32 slot_idx = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    s32 offset = 0xc0;
    if (slot_idx < 3u)
        offset += static_cast<s32>(slot_idx * 4u);
    void* dt_ptr = detail::readPtr(time_mgr, offset);
    return std::bit_cast<f32>(detail::readField<u32>(dt_ptr, 0x0));
}

} // namespace

void AnmDrivenSpeedBackWalk::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* ctrl = botw::abi::call<void*>(0x037966a8u, actor);
    if (ctrl == nullptr) {
        setFailed();
        return;
    }

    const f32 zero = detail::readGlobal<f32>(0x100199f0u);
    const f32 half = detail::readGlobal<f32>(0x10019a10u);
    const f32 three = detail::readGlobal<f32>(0x10019a14u);
    const f32 eps = detail::readGlobal<f32>(0x10019a18u);

    botw::GuestLocal<BackWalkVec3Bits> up_vec{};
    backWalkNormalizeUpFromGravity(ctrl, *up_vec, zero, half, three, eps);

    void* actor_now = detail::ptrOf(mActor);
    const f32 ax = std::bit_cast<f32>(detail::readField<u32>(actor_now, 0x204));
    const f32 ay = std::bit_cast<f32>(detail::readField<u32>(actor_now, 0x214));
    const f32 az = std::bit_cast<f32>(detail::readField<u32>(actor_now, 0x224));
    void* target_pos = detail::ptrOf(mTargetPos_d);
    const f32 tx = std::bit_cast<f32>(detail::readField<u32>(target_pos, 0x0));
    const f32 ty = std::bit_cast<f32>(detail::readField<u32>(target_pos, 0x4));
    const f32 tz = std::bit_cast<f32>(detail::readField<u32>(target_pos, 0x8));

    botw::GuestLocal<BackWalkVec3Bits> away_vec{};
    away_vec->x = std::bit_cast<u32>(ax - tx);
    away_vec->y = std::bit_cast<u32>(ay - ty);
    away_vec->z = std::bit_cast<u32>(az - tz);
    botw::abi::call<void>(0x037cfcc4u, away_vec.ptr(), away_vec.ptr(), up_vec.ptr());

    const f32 away_x = std::bit_cast<f32>(static_cast<u32>(away_vec->x));
    const f32 away_y = std::bit_cast<f32>(static_cast<u32>(away_vec->y));
    const f32 away_z = std::bit_cast<f32>(static_cast<u32>(away_vec->z));
    const f32 away_sq = std::fmaf(away_z, away_z, std::fmaf(away_x, away_x, away_y * away_y));
    f32 dist = away_sq;
    if (away_sq > zero) {
        const f32 inv = backWalkInvSqrt(away_sq, half, three);
        away_vec->x = std::bit_cast<u32>(away_x * inv);
        away_vec->y = std::bit_cast<u32>(away_y * inv);
        away_vec->z = std::bit_cast<u32>(away_z * inv);
        dist = away_sq * inv;
    }

    botw::abi::call<void>(0x02b7f8a0u, mTurnState, detail::ptrOf(mActor));
    const u32 weapon_idx = detail::readField<u32>(detail::ptrOf(mWeaponIdx_s), 0x0);
    const f32 weapon_range = botw::abi::call<f32>(0x02b6bce4u, detail::ptrOf(mActor), weapon_idx);
    const f32 finish_dist =
        std::bit_cast<f32>(detail::readField<u32>(detail::ptrOf(mFinishDist_s), 0x0));
    const f32 threshold = finish_dist + weapon_range;
    if (dist > threshold && !(std::bit_cast<f32>(detail::readField<u32>(this, 0x50)) > eps)) {
        setFinished();
        return;
    }

    if (botw::abi::call<u32>(0x02c1b5c4u, detail::ptrOf(mActor), 0u) != 0u) {
        botw::abi::call<void>(0x037924b4u, &mTimer5C);
        if (!(std::bit_cast<f32>(detail::readField<u32>(this, 0x5c)) > eps))
            setFailed();
    } else {
        const u32 reset_cur = detail::readGlobal<u32>(0x10019a1cu);
        const u32 reset_limit = detail::readGlobal<u32>(0x100199f4u);
        detail::writeField<u32>(this, 0x5c, reset_cur);
        detail::writeField<u32>(this, 0x64, reset_limit);
        detail::writeField<u32>(this, 0x60, reset_cur);
    }

    if (std::bit_cast<f32>(detail::readField<u32>(this, 0x50)) > eps)
        botw::abi::call<void>(0x037924b4u, &mTimer50);

    const f32 wall_dist = detail::readGlobal<f32>(0x10019a20u);
    if (botw::abi::call<u32>(0x02b6882cu, detail::ptrOf(mActor), away_vec.ptr(), 0u, 1u, 0u,
                             wall_dist) != 0u) {
        setFailed();
        return;
    }

    const f32 rot_spd_init =
        std::bit_cast<f32>(detail::readField<u32>(detail::ptrOf(mRotSpd_s), 0x0));
    f32 max_step = rot_spd_init * detail::readGlobal<f32>(0x10019a24u);
    const f32 min_step_base = rot_spd_init * detail::readGlobal<f32>(0x10019a28u);

    const f32 dt1 = backWalkReadDeltaTime();
    const f32 rate = detail::readGlobal<f32>(0x10019a30u) -
                     botw::abi::call<f32>(0x0202356cu, detail::readGlobal<f32>(0x10019a2cu), dt1);
    const f32 dt2 = backWalkReadDeltaTime();
    max_step = max_step * dt2;
    const f32 dt3 = backWalkReadDeltaTime();
    const f32 min_step = min_step_base * dt3;

    const f32 rot_spd_goal =
        std::bit_cast<f32>(detail::readField<u32>(detail::ptrOf(mRotSpd_s), 0x0));
    const f32 cur_rot_spd = std::bit_cast<f32>(detail::readField<u32>(this, 0x28));
    const f32 diff = rot_spd_goal - cur_rot_spd;
    const f32 abs_diff = std::fabs(diff);
    f32 next_rot_spd = rot_spd_goal;
    if (abs_diff > min_step) {
        const f32 step = abs_diff * rate;
        if (step > max_step) {
            next_rot_spd = (diff < zero) ? (cur_rot_spd - max_step) : (cur_rot_spd + max_step);
        } else if (step < min_step) {
            next_rot_spd = (diff < zero) ? (cur_rot_spd - min_step) : (cur_rot_spd + min_step);
        } else {
            next_rot_spd = std::fmaf(diff, rate, cur_rot_spd);
        }
    }
    mCurRotSpd = next_rot_spd;

    void* front_actor = detail::ptrOf(mActor);
    botw::GuestLocal<BackWalkVec3Bits> front_vec{};
    front_vec->x = detail::readField<u32>(front_actor, 0x200);
    front_vec->y = detail::readField<u32>(front_actor, 0x210);
    front_vec->z = detail::readField<u32>(front_actor, 0x220);

    botw::GuestLocal<BackWalkVec3Bits> up_front{};
    backWalkNormalizeUpFromGravity(ctrl, *up_front, zero, half, three, eps);
    botw::abi::call<void>(0x037cfcc4u, front_vec.ptr(), front_vec.ptr(), up_front.ptr());

    f32 fx = std::bit_cast<f32>(static_cast<u32>(front_vec->x));
    f32 fy = std::bit_cast<f32>(static_cast<u32>(front_vec->y));
    f32 fz = std::bit_cast<f32>(static_cast<u32>(front_vec->z));
    const f32 front_sq = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
    if (front_sq > zero) {
        const f32 inv = backWalkInvSqrt(front_sq, half, three);
        fx = fx * inv;
        fy = fy * inv;
        fz = fz * inv;
        front_vec->x = std::bit_cast<u32>(fx);
        front_vec->y = std::bit_cast<u32>(fy);
        front_vec->z = std::bit_cast<u32>(fz);
    }

    const u32 neg_ax_bits = backWalkNegF32Bits(static_cast<u32>(away_vec->x));
    const u32 neg_ay_bits = backWalkNegF32Bits(static_cast<u32>(away_vec->y));
    const u32 neg_az_bits = backWalkNegF32Bits(static_cast<u32>(away_vec->z));
    const f32 dot_xy = fx * std::bit_cast<f32>(neg_ax_bits) + fy * std::bit_cast<f32>(neg_ay_bits);
    const f32 dot = std::fmaf(fz, std::bit_cast<f32>(neg_az_bits), dot_xy);
    const f32 cos_limit = botw::abi::call<f32>(0x0205495cu, detail::readGlobal<f32>(0x10019a34u));

    botw::GuestLocal<BackWalkVec3Bits> neg_away{};
    neg_away->x = neg_ax_bits;
    neg_away->y = neg_ay_bits;
    neg_away->z = neg_az_bits;

    botw::GuestLocal<BackWalkVec3Bits> up_turn{};
    backWalkNormalizeUpFromGravity(ctrl, *up_turn, zero, half, three, eps);

    const f32 rot_add_ratio =
        std::bit_cast<f32>(detail::readField<u32>(detail::ptrOf(mRotAddRatio_s), 0x0));
    const f32 rot_spd = std::bit_cast<f32>(detail::readField<u32>(detail::ptrOf(mRotSpd_s), 0x0));
    const f32 turn_scale = detail::readGlobal<f32>(dot < cos_limit ? 0x10019a3cu : 0x10019a38u);
    botw::abi::call<void>(0x02b7fe28u, mTurnState, neg_away.ptr(), up_turn.ptr(), 1u, rot_add_ratio,
                          rot_spd, rot_spd * turn_scale);

    void* anim_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
    void* vel_ptr = botw::abi::call<void*>(0x0370eda4u, anim_ctrl);
    const f32 vx = std::bit_cast<f32>(detail::readField<u32>(vel_ptr, 0x0));
    const f32 vz = std::bit_cast<f32>(detail::readField<u32>(vel_ptr, 0x8));
    const f32 xz_sq = std::fmaf(vx, vx, vz * vz);
    const f32 speed_factor = (xz_sq > zero) ? backWalkInvSqrt(xz_sq, half, three) : zero;
    const f32 speed = speed_factor * xz_sq;

    void* tail_actor = detail::ptrOf(mActor);
    botw::GuestLocal<BackWalkVec3Bits> neg_front{};
    neg_front->x = backWalkNegF32Bits(detail::readField<u32>(tail_actor, 0x200));
    neg_front->y = backWalkNegF32Bits(detail::readField<u32>(tail_actor, 0x210));
    neg_front->z = backWalkNegF32Bits(detail::readField<u32>(tail_actor, 0x220));

    botw::abi::call<void>(0x02b738c0u, ctrl, speed);
    botw::abi::call<void>(0x02b63230u, ctrl, neg_front.ptr());
    botw::abi::call<void>(0x02b81480u, mTurnState, ctrl);
}

void AnmDrivenSpeedBackWalk::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mRotAddRatio_s, "RotAddRatio");
    getStaticParam(&mFinishDist_s, "FinishDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool AnmDrivenSpeedBackWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048756cu, 0x10487568u, 0x100199e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100199d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100199c0u>>(type);
}

BOTW_EXPORT(0x020d1170, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020d136c, &AnmDrivenSpeedBackWalk::calc_);
BOTW_EXPORT(0x020d1ebc, &AnmDrivenSpeedBackWalk::loadParams_);
BOTW_EXPORT(0x020d23a8, &AnmDrivenSpeedBackWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
