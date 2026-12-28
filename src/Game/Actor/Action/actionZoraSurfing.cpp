// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionZoraSurfing.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

f32 invSqrtZora(f32 value, f32 half, f32 three) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * static_cast<f64>(half));
    return static_cast<f32>(-std::fma(static_cast<f64>(est_sq), static_cast<f64>(value),
                                      -static_cast<f64>(three))) *
           half_est;
}

f32 scaledInvSqrtZora(f32 value, f32 scale, f32 half, f32 three) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_scaled = static_cast<f32>(est * static_cast<f64>(scale)) * half;
    return static_cast<f32>(-std::fma(static_cast<f64>(est_sq), static_cast<f64>(value),
                                      -static_cast<f64>(three))) *
           half_scaled;
}

f32 readZoraFrameScale(s32 base_offset) {
    void* world_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x0434c300u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const s32 offset = base_offset + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    void* frame_ptr = detail::readPtr(world_mgr, offset);
    return detail::readField<f32>(frame_ptr, 0);
}

void copyZoraVec3Raw(void* dst, const void* src) {
    detail::writeField<u32>(dst, 0x0, detail::readField<u32>(src, 0x0));
    detail::writeField<u32>(dst, 0x4, detail::readField<u32>(src, 0x4));
    detail::writeField<u32>(dst, 0x8, detail::readField<u32>(src, 0x8));
}

void writeZoraVec3(void* dst, f32 x, f32 y, f32 z) {
    detail::writeField<f32>(dst, 0x0, x);
    detail::writeField<f32>(dst, 0x4, y);
    detail::writeField<f32>(dst, 0x8, z);
}

f32 addCalcZora(f32 current, f32 target, f32 remain_ratio, f32 max_step_base, f32 min_step_base,
                f32 zero, f32 one) {
    const f32 gain =
        one - botw::abi::call<f32>(0x0421067cu, remain_ratio, readZoraFrameScale(0xc0));
    const f32 max_step = max_step_base * readZoraFrameScale(0xc0);
    const f32 min_step = min_step_base * readZoraFrameScale(0xc0);
    const f32 diff = target - current;
    const f32 abs_diff = std::fabs(diff);
    if (!(abs_diff > min_step))
        return target;
    const f32 step = abs_diff * gain;
    if (step > max_step)
        return diff < zero ? current - max_step : current + max_step;
    if (step < min_step)
        return diff < zero ? current - min_step : current + min_step;
    return std::fmaf(diff, gain, current);
}

} // namespace

void ZoraSurfing::loadParams_() {
    getStaticParam(&mRotRadPerSec_s, "RotRadPerSec");
    getStaticParam(&mWallHitTime_s, "WallHitTime");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mFinHeight_s, "FinHeight");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatRadius_s, "FloatRadius");
    getStaticParam(&mFloatCycleTime_s, "FloatCycleTime");
    getStaticParam(&mChangeDepthSpeed_s, "ChangeDepthSpeed");
    getStaticParam(&mOnRailDistance_s, "OnRailDistance");
    getStaticParam(&mFarDistance_s, "FarDistance");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mIsClampRotVel_s, "IsClampRotVel");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mASNameJump_s, "ASNameJump");
    getStaticParam(&mAddCalcStickX_s, "AddCalcStickX");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

bool ZoraSurfing::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void ZoraSurfing::calc_() {
    if (detail::readField<s32>(this, 0x58) == 1) {
        detail::vcallAt<void>(this, 0x0c, 0x114);
        void* pos_src = botw::abi::call<void*>(0x033a6198u, detail::fieldPtr(this, 0x30));
        copyZoraVec3Raw(detail::fieldPtr(this, 0x60), pos_src);
        botw::abi::call<void>(0x0247044cu, this, detail::fieldPtr(this, 0x78));
    }

    const f32 c_zero = detail::readGlobal<f32>(0x100be9ccu);
    void* actor = nullptr;
    void* rb = nullptr;
    if (detail::readField<u8>(this, 0x5c) != 0u) {
        const s32 state = detail::readField<s32>(this, 0x58);
        if (state == 0 || state == 3) {
            botw::abi::call<void>(0x02470c10u, this);
        } else if (state == 1) {
            const u32 cur_idx =
                static_cast<u32>(detail::floatToS32(detail::readField<f32>(this, 0x48)));
            const u32 prev_idx =
                static_cast<u32>(detail::floatToS32(detail::readField<f32>(this, 0x28)));
            if (cur_idx != prev_idx)
                detail::vcallAt<void>(this, 0x0c, 0x124);
            botw::abi::call<void>(0x02470680u, this);
        } else if (state == 2) {
            detail::vcallAt<void>(this, 0x0c, 0x124);
        }
        actor = detail::ptrOf(mActor);
        rb = botw::abi::call<void*>(0x037966a8u, actor);
    } else {
        if (detail::readField<u8>(this, 0x5d) != 0u && detail::readField<s32>(this, 0x58) == 1) {
            const u32 cur_idx =
                static_cast<u32>(detail::floatToS32(detail::readField<f32>(this, 0x48)));
            const u32 prev_idx =
                static_cast<u32>(detail::floatToS32(detail::readField<f32>(this, 0x28)));
            if (cur_idx != prev_idx) {
                const f32 dist =
                    botw::abi::call<f32>(0x033aa804u, detail::readPtr(this, 0x2c), cur_idx);
                if (dist > c_zero)
                    botw::abi::call<void>(0x02470b6cu, this);
            }
        }
        actor = detail::ptrOf(mActor);
        rb = botw::abi::call<void*>(0x037966a8u, actor);
    }

    if (rb == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x02470c50u, this);
    void* anim_ctrl = detail::readPtr(actor, 0x394);
    if (anim_ctrl == nullptr) {
        detail::setFailed(this);
        return;
    }

    const f32 c_half = detail::readGlobal<f32>(0x100be9e0u);
    const f32 c_one = detail::readGlobal<f32>(0x100be9d4u);
    const f32 c_min_step_base = detail::readGlobal<f32>(0x100be9fcu);
    const f32 c_target_alt = detail::readGlobal<f32>(0x100bea00u);
    const f32 rb_depth = detail::readField<f32>(rb, 0x1cc);

    bool is_in_water = false;
    f32 target_blend = c_target_alt;
    if (detail::readField<u8>(this, 0x134) != 0u) {
        if (rb_depth > c_zero) {
            is_in_water = true;
            target_blend = c_one;
        }
    } else {
        const f32 in_water_depth = detail::readField<f32>(detail::ptrOf(mInWaterDepth_s), 0x0);
        const f32 float_depth = detail::readField<f32>(detail::ptrOf(mFloatDepth_s), 0x0);
        if (rb_depth > std::fmaf(float_depth, c_half, in_water_depth)) {
            is_in_water = true;
            target_blend = c_one;
        }
    }

    const f32 blend = addCalcZora(detail::readField<f32>(this, 0x12c), target_blend, c_half, c_half,
                                  c_min_step_base, c_zero, c_one);
    detail::writeField<f32>(this, 0x12c, blend);

    botw::GuestLocal<sead::Vector3f> move_dir;
    botw::GuestLocal<sead::Vector3f> ang_dir;
    copyZoraVec3Raw(move_dir.ptr(), botw::abi::call<void*>(0x0370eda4u, anim_ctrl));
    copyZoraVec3Raw(ang_dir.ptr(), botw::abi::call<void*>(0x0370edecu, anim_ctrl));

    if (botw::abi::call<u32>(0x03798bfcu, actor) != 0u) {
        const f32 scale = detail::readField<f32>(actor, 0x530);
        writeZoraVec3(move_dir.ptr(), (detail::readField<f32>(move_dir.ptr(), 0x0) * scale) * blend,
                      (detail::readField<f32>(move_dir.ptr(), 0x4) * scale) * blend,
                      (detail::readField<f32>(move_dir.ptr(), 0x8) * scale) * blend);
    } else {
        writeZoraVec3(move_dir.ptr(), detail::readField<f32>(move_dir.ptr(), 0x0) * blend,
                      detail::readField<f32>(move_dir.ptr(), 0x4) * blend,
                      detail::readField<f32>(move_dir.ptr(), 0x8) * blend);
    }

    botw::GuestLocal<sead::Vector3f> actor_front;
    detail::writeField<u32>(actor_front.ptr(), 0x0, detail::readField<u32>(actor, 0x200));
    detail::writeField<u32>(actor_front.ptr(), 0x4, detail::readField<u32>(actor, 0x210));
    detail::writeField<u32>(actor_front.ptr(), 0x8, detail::readField<u32>(actor, 0x220));

    botw::abi::call<void>(0x0344a29cu, rb, actor_front.ptr());
    botw::abi::call<void>(0x0344a2b8u, rb, c_one);
    botw::abi::call<void>(0x0344a2c8u, rb, c_zero);

    botw::GuestLocal<detail::LocalStorage<0x30u>> rb_mtx;
    botw::abi::call<void>(0x0344e6a0u, rb, rb_mtx.ptr());
    botw::abi::call<void>(0x03c6fe08u, rb_mtx.ptr(), move_dir.ptr(), move_dir.ptr());

    botw::GuestLocal<sead::Vector3f> to_target_xz;
    writeZoraVec3(to_target_xz.ptr(),
                  detail::readField<f32>(this, 0x60) - detail::readField<f32>(actor, 0x204), c_zero,
                  detail::readField<f32>(this, 0x68) - detail::readField<f32>(actor, 0x224));

    const f32 c_three = detail::readGlobal<f32>(0x100be9e4u);
    const f32 ttx = detail::readField<f32>(to_target_xz.ptr(), 0x0);
    const f32 ttz = detail::readField<f32>(to_target_xz.ptr(), 0x8);
    const f32 dist_xz_sq = std::fmaf(ttx, ttx, ttz * ttz);
    const f32 dist_xz_inv = dist_xz_sq > c_zero ? invSqrtZora(dist_xz_sq, c_half, c_three) : c_zero;
    const f32 dist_xz = dist_xz_inv * dist_xz_sq;

    botw::GuestLocal<sead::Vector3f> neg_rb_vel;
    writeZoraVec3(neg_rb_vel.ptr(), -detail::readField<f32>(rb, 0x40),
                  -detail::readField<f32>(rb, 0x44), -detail::readField<f32>(rb, 0x48));
    const f32 nvx = detail::readField<f32>(neg_rb_vel.ptr(), 0x0);
    const f32 nvy = detail::readField<f32>(neg_rb_vel.ptr(), 0x4);
    const f32 nvz = detail::readField<f32>(neg_rb_vel.ptr(), 0x8);
    f32 neg_vel_len = std::fmaf(nvz, nvz, std::fmaf(nvx, nvx, nvy * nvy));
    if (neg_vel_len > c_zero) {
        const f32 inv = invSqrtZora(neg_vel_len, c_half, c_three);
        writeZoraVec3(neg_rb_vel.ptr(), nvx * inv, nvy * inv, nvz * inv);
        neg_vel_len *= inv;
    }

    const f32 c_dist_thresh = detail::readGlobal<f32>(0x100bea04u);
    if (neg_vel_len < c_dist_thresh)
        copyZoraVec3Raw(neg_rb_vel.ptr(), detail::globalPtr(0x10549de8u));

    botw::GuestLocal<sead::Vector3f> saved_neg_vel;
    botw::GuestLocal<sead::Vector3f> move_front;
    copyZoraVec3Raw(saved_neg_vel.ptr(), neg_rb_vel.ptr());
    copyZoraVec3Raw(move_front.ptr(), actor_front.ptr());

    const f32 fin_radius = detail::readField<f32>(detail::ptrOf(mFinRadius_s), 0x0);
    if (fin_radius > c_zero && readZoraFrameScale(0xc0) > c_zero) {
        const f32 max_speed = dist_xz / readZoraFrameScale(0xc0);
        const f32 mdx = detail::readField<f32>(move_dir.ptr(), 0x0);
        const f32 mdy = detail::readField<f32>(move_dir.ptr(), 0x4);
        const f32 mdz = detail::readField<f32>(move_dir.ptr(), 0x8);
        const f32 mv_sq = std::fmaf(mdy, mdy, mdx * mdx) + mdz * mdz;
        if (mv_sq > max_speed * max_speed && mv_sq > c_zero) {
            const f32 scale = scaledInvSqrtZora(mv_sq, max_speed, c_half, c_three);
            writeZoraVec3(move_dir.ptr(), mdx * scale, mdy * scale, mdz * scale);
        }
    }

    const f32 mdx = detail::readField<f32>(move_dir.ptr(), 0x0);
    const f32 mdz = detail::readField<f32>(move_dir.ptr(), 0x8);
    const f32 move_xz_sq = mdx * mdx + mdz * mdz;
    const f32 c_fps = detail::readGlobal<f32>(0x100be9e8u);
    const f32 move_xz_inv = move_xz_sq > c_zero ? invSqrtZora(move_xz_sq, c_half, c_three) : c_zero;
    const f32 move_speed = (move_xz_inv * move_xz_sq) * c_fps;
    writeZoraVec3(move_front.ptr(), detail::readField<f32>(move_front.ptr(), 0x0) * move_speed,
                  detail::readField<f32>(move_front.ptr(), 0x4) * move_speed,
                  detail::readField<f32>(move_front.ptr(), 0x8) * move_speed);

    if (is_in_water) {
        const f32 k = detail::readField<f32>(this, 0x130);
        writeZoraVec3(move_front.ptr(),
                      std::fmaf(detail::readField<f32>(saved_neg_vel.ptr(), 0x0), k,
                                detail::readField<f32>(move_front.ptr(), 0x0)),
                      std::fmaf(detail::readField<f32>(saved_neg_vel.ptr(), 0x4), k,
                                detail::readField<f32>(move_front.ptr(), 0x4)),
                      std::fmaf(detail::readField<f32>(saved_neg_vel.ptr(), 0x8), k,
                                detail::readField<f32>(move_front.ptr(), 0x8)));
        if (detail::readField<u8>(this, 0x134) == 0u)
            botw::abi::call<void>(0x02b16ef0u, rb);
        botw::abi::call<void>(0x0344ae90u, rb, move_front.ptr());
    } else {
        botw::abi::call<void>(0x02b16f24u, rb);
        const f32 mfx = detail::readField<f32>(move_front.ptr(), 0x0);
        const f32 mfz = detail::readField<f32>(move_front.ptr(), 0x8);
        const f32 mf_sq = std::fmaf(mfx, mfx, mfz * mfz);
        const f32 mf_inv = mf_sq > c_zero ? invSqrtZora(mf_sq, c_half, c_three) : c_zero;
        botw::abi::call<void>(0x03448b44u, rb, mf_inv * mf_sq);
    }

    detail::writeField<u8>(this, 0x134, is_in_water ? 1u : 0u);
    bool clamp_turn = false;

    if (!(detail::readField<f32>(to_target_xz.ptr(), 0x0) == c_zero &&
          detail::readField<f32>(to_target_xz.ptr(), 0x8) == c_zero)) {
        const f32 tx = detail::readField<f32>(to_target_xz.ptr(), 0x0);
        const f32 ty = detail::readField<f32>(to_target_xz.ptr(), 0x4);
        const f32 tz = detail::readField<f32>(to_target_xz.ptr(), 0x8);
        const f32 t_sq = std::fmaf(tz, tz, std::fmaf(tx, tx, ty * ty));
        if (t_sq > c_zero) {
            const f32 inv = invSqrtZora(t_sq, c_half, c_three);
            writeZoraVec3(to_target_xz.ptr(), tx * inv, ty * inv, tz * inv);
        }

        botw::GuestLocal<sead::Vector3f> axis_buf;
        botw::GuestLocal<be<f32>> angle_buf;
        botw::abi::call<void>(0x037cd9b8u, axis_buf.ptr(), angle_buf.ptr(), actor_front.ptr(),
                              to_target_xz.ptr(), detail::globalPtr(0x10549de8u));
        const f32 signed_ang =
            static_cast<f32>(*angle_buf) * detail::readField<f32>(axis_buf.ptr(), 0x4);
        const f32 fin_rot = detail::readField<f32>(detail::ptrOf(mFinRotate_s), 0x0);
        if (std::fabs(signed_ang) < fin_rot)
            clamp_turn = true;

        if (detail::readField<u8>(detail::ptrOf(mIsClampRotVel_s), 0x0) != 0u) {
            f32 cur_ang_y = detail::readField<f32>(ang_dir.ptr(), 0x4);
            if (clamp_turn) {
                const f32 rot_rad = detail::readField<f32>(detail::ptrOf(mRotRadPerSec_s), 0x0);
                const f32 q = rot_rad / c_fps;
                cur_ang_y = signed_ang < c_zero ? -q : q;
                detail::writeField<f32>(ang_dir.ptr(), 0x4, cur_ang_y);
            }
            const f32 dt_ang = readZoraFrameScale(0x3c);
            if (std::fabs(cur_ang_y * dt_ang) > std::fabs(signed_ang))
                detail::writeField<f32>(ang_dir.ptr(), 0x4, signed_ang / dt_ang);
        }
    }

    botw::GuestLocal<sead::Vector3f> ang_vel_scaled;
    writeZoraVec3(ang_vel_scaled.ptr(), detail::readField<f32>(ang_dir.ptr(), 0x0) * c_fps,
                  detail::readField<f32>(ang_dir.ptr(), 0x4) * c_fps,
                  detail::readField<f32>(ang_dir.ptr(), 0x8) * c_fps);
    botw::abi::call<void>(0x0344afc8u, rb, ang_vel_scaled.ptr());

    botw::GuestLocal<detail::LocalStorage<0x8u>> zero_pair;
    detail::writeField<u32>(zero_pair.ptr(), 0x0, 0u);
    detail::writeField<u32>(zero_pair.ptr(), 0x4, 0u);
    const f32 anim_param = botw::abi::call<f32>(0x03712f44u, anim_ctrl, 1u, zero_pair.ptr());

    const f32 c_neg_one = detail::readGlobal<f32>(0x100bea08u);
    f32 goal_val = 0.0f;
    if (dist_xz < c_dist_thresh) {
        detail::writeField<f32>(this, 0xfc, c_zero);
        detail::writeField<f32>(this, 0x100, c_zero);
        detail::writeField<f32>(this, 0x104, c_zero);
        goal_val = botw::abi::call<f32>(0x032f61dcu, detail::fieldPtr(this, 0x108), c_zero);
    } else {
        const f32 tx = detail::readField<f32>(to_target_xz.ptr(), 0x0);
        const f32 ty = detail::readField<f32>(to_target_xz.ptr(), 0x4);
        const f32 tz = detail::readField<f32>(to_target_xz.ptr(), 0x8);
        const f32 fx = detail::readField<f32>(actor_front.ptr(), 0x0);
        const f32 fy = detail::readField<f32>(actor_front.ptr(), 0x4);
        const f32 fz = detail::readField<f32>(actor_front.ptr(), 0x8);
        f32 dot = std::fmaf(tz, fz, tx * fx + ty * fy);
        if (dot < c_neg_one)
            dot = c_neg_one;
        else if (dot > c_one)
            dot = c_one;
        const f32 angle = botw::abi::call<f32>(0x04211114u, dot);
        const f32 cross_y = std::fmaf(fx, tz, -(tx * fz));
        const f32 neg_sign = -(cross_y >= 0.0f ? c_one : c_neg_one);

        f32 raw_val = 0.0f;
        if (clamp_turn) {
            botw::GuestLocal<detail::LocalStorage<0x8u>> zero_pair_turn;
            detail::writeField<u32>(zero_pair_turn.ptr(), 0x0, 0u);
            detail::writeField<u32>(zero_pair_turn.ptr(), 0x4, 0u);
            const f32 cur_anim =
                botw::abi::call<f32>(0x03712f44u, anim_ctrl, 1u, zero_pair_turn.ptr());
            raw_val = botw::abi::call<f32>(0x032f5e4cu, detail::fieldPtr(this, 0xe4), -cur_anim);
        } else {
            const f32 ratio = (angle * neg_sign) / detail::readField<f32>(this, 0x128);
            raw_val = botw::abi::call<f32>(0x032f5e4cu, detail::fieldPtr(this, 0xe4), ratio);
        }

        if (raw_val < c_neg_one)
            raw_val = c_neg_one;
        else if (raw_val > c_one)
            raw_val = c_one;
        goal_val = botw::abi::call<f32>(0x032f61dcu, detail::fieldPtr(this, 0x108), raw_val);
    }

    const void* stick_params_ptr = detail::ptrOf(mAddCalcStickX_s);
    const f32 stick_ratio = detail::readField<f32>(stick_params_ptr, 0x0);
    const f32 stick_max = detail::readField<f32>(stick_params_ptr, 0x4);
    const f32 stick_min = detail::readField<f32>(stick_params_ptr, 0x8);

    f32 next_anim = 0.0f;
    if (clamp_turn && detail::readField<u8>(detail::ptrOf(mIsClampRotVel_s), 0x0) != 0u) {
        const f32 c_clamp_ratio = detail::readGlobal<f32>(0x100bea0cu);
        next_anim = addCalcZora(anim_param, goal_val, c_clamp_ratio, c_target_alt, c_min_step_base,
                                c_zero, c_one);
    } else {
        next_anim = addCalcZora(anim_param, goal_val, c_one - stick_ratio, stick_max, stick_min,
                                c_zero, c_one);
    }

    botw::abi::call<void>(0x03713060u, anim_ctrl, 1u, 0u, next_anim);
    botw::abi::call<void>(0x03713060u, anim_ctrl, 2u, 0u, c_one);

    if (botw::abi::call<u32>(0x02470580u, this) != 0u) {
        detail::writeField<u8>(this, 0x5c, 1u);
        if (detail::readGlobal<u32>(0x104868f4u) == 0u) {
            detail::writeGlobal<u32>(0x104868f4u, 1u);
            detail::writeGlobal<u32>(0x104868f8u, 0x100be9bcu);
        }
        void* cur_actor = detail::ptrOf(mActor);
        if (cur_actor != nullptr &&
            detail::vcallAt<u32>(cur_actor, 0xe8, 0x0c, detail::globalPtr(0x104868f8u)) != 0u) {
            const u32 flags = detail::readField<u32>(cur_actor, 0xb34);
            detail::writeField<u32>(cur_actor, 0xb34, flags & 0xefffffffu);
        }
        const u32 handle =
            botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0xdc), cur_actor);
        botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0xdc), handle);
    }

    if (botw::abi::call<u32>(0x0339a0e0u, detail::ptrOf(mActor)) != 0u &&
        botw::abi::call<u32>(0x0339a0d0u, detail::ptrOf(mActor)) != 0u &&
        detail::readField<u8>(this, 0x135) == 0u) {
        detail::writeField<u8>(this, 0x135, 1u);
        detail::vcallAt<void>(this, 0x0c, 0x134);
    }

    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
        detail::writeField<u8>(this, 0x135, 0u);
        detail::vcallAt<void>(this, 0x0c, 0x134);
    }
}

void ZoraSurfing::leave_() {}

bool ZoraSurfing::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b08cu, 0x1048b088u, 0x100be98cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100be97cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100be96cu>>(type);
}

BOTW_EXPORT(0x0247292c, &ZoraSurfing::loadParams_);

BOTW_EXPORT(0x024701d0, &ZoraSurfing::init_);
BOTW_EXPORT(0x02470d80, &ZoraSurfing::calc_);
BOTW_EXPORT(0x02472928, &ZoraSurfing::leave_);
BOTW_EXPORT(0x02473a50, &ZoraSurfing::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
