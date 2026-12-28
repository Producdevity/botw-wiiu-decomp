// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNpcSwimMove.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

f32 invSqrtSwimMove(f32 value, f32 half, f32 three) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * static_cast<f64>(half));
    return -std::fmaf(est_sq, value, -three) * half_est;
}

f32 scaledInvSqrtSwimMove(f32 value, f32 scale, f32 half, f32 three) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_scaled = static_cast<f32>(est * static_cast<f64>(scale)) * half;
    return -std::fmaf(est_sq, value, -three) * half_scaled;
}

f32 readFrameScaleSwimMove(s32 base_offset) {
    void* world_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x020077c4u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const s32 offset = base_offset + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    return detail::readField<f32>(detail::readPtr(world_mgr, offset), 0x0);
}

f32 smoothTowardsSwimMove(f32 current, f32 target, f32 rate_base, f32 max_rate, f32 min_rate,
                          f32 one, f32 zero) {
    const f32 k = one - botw::abi::call<f32>(0x0421067cu, rate_base, readFrameScaleSwimMove(0xc0));
    const f32 max_step = max_rate * readFrameScaleSwimMove(0xc0);
    const f32 min_step = min_rate * readFrameScaleSwimMove(0xc0);
    const f32 diff = target - current;
    const f32 abs_diff = std::fabs(diff);
    if (!(abs_diff > min_step))
        return target;
    const f32 step = abs_diff * k;
    if (step > max_step)
        return (diff >= zero) ? (current + max_step) : (current - max_step);
    if (step >= min_step)
        return std::fmaf(diff, k, current);
    return (diff >= zero) ? (current + min_step) : (current - min_step);
}

f32 queryAsParamSwimMove(void* as_ctrl) {
    botw::GuestLocal<std::array<be<u32>, 2>> key_pair{};
    (*key_pair)[0] = detail::readGlobal<u32>(0x100860c4u);
    (*key_pair)[1] = detail::readGlobal<u32>(0x100860c8u);
    return botw::abi::call<f32>(0x03712f44u, as_ctrl, 1u, key_pair.ptr(), 0u);
}

void copyVec3WordsSwimMove(void* dst, const void* src, s32 src_off = 0) {
    detail::writeField<u32>(dst, 0x0, detail::readField<u32>(src, src_off));
    detail::writeField<u32>(dst, 0x4, detail::readField<u32>(src, src_off + 4));
    detail::writeField<u32>(dst, 0x8, detail::readField<u32>(src, src_off + 8));
}

} // namespace

void NpcSwimMove::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* phys = botw::abi::call<void*>(0x037966a8u, actor);
    if (phys == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x02322ca8u, this);
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u)
        return;

    void* as_ctrl = detail::readPtr(actor, 0x394);
    if (as_ctrl == nullptr) {
        detail::setFailed(this);
        return;
    }

    const u32 c_one_bits = detail::readGlobal<u32>(0x10086144u);
    const f32 c_one = std::bit_cast<f32>(c_one_bits);
    const u32 c_zero_bits = detail::readGlobal<u32>(0x1008613cu);
    const f32 c_zero = std::bit_cast<f32>(c_zero_bits);
    const f32 c_rate_base = detail::readGlobal<f32>(0x10086148u);
    const f32 c_eps_scale = detail::readGlobal<f32>(0x10086168u);
    const f32 c_low_target = detail::readGlobal<f32>(0x1008616cu);
    const f32 cur_depth = detail::readField<f32>(phys, 0x1cc);

    u32 in_water = 0u;
    f32 target_blend = c_low_target;
    if (detail::readField<u8>(this, 0xa4) != 0u) {
        if (cur_depth > c_zero) {
            in_water = 1u;
            target_blend = c_one;
        }
    } else {
        const f32 in_depth = static_cast<f32>(*detail::ptrOf(mInWaterDepth_s));
        const f32 float_depth = static_cast<f32>(*detail::ptrOf(mFloatDepth_s));
        if (cur_depth > std::fmaf(float_depth, c_rate_base, in_depth)) {
            in_water = 1u;
            target_blend = c_one;
        }
    }

    const f32 cur_blend = detail::readField<f32>(this, 0x9c);
    detail::writeField<f32>(this, 0x9c,
                            smoothTowardsSwimMove(cur_blend, target_blend, c_rate_base, c_rate_base,
                                                  c_eps_scale, c_one, c_zero));

    botw::GuestLocal<std::array<be<f32>, 3>> lin_vel{};
    copyVec3WordsSwimMove(lin_vel.ptr(), botw::abi::call<void*>(0x0370eda4u, as_ctrl));
    botw::GuestLocal<std::array<be<f32>, 3>> ang_vel{};
    copyVec3WordsSwimMove(ang_vel.ptr(), botw::abi::call<void*>(0x0370edecu, as_ctrl));

    if (botw::abi::call<u32>(0x03798bfcu, actor) != 0u) {
        const f32 actor_scale = detail::readField<f32>(detail::ptrOf(mActor), 0x530);
        (*lin_vel)[0] = static_cast<f32>((*lin_vel)[0]) * actor_scale;
        (*lin_vel)[1] = static_cast<f32>((*lin_vel)[1]) * actor_scale;
        (*lin_vel)[2] = static_cast<f32>((*lin_vel)[2]) * actor_scale;
    }

    if (botw::abi::call<u32>(0x0344a570u, phys) != 0u) {
        const f32 blend = detail::readField<f32>(this, 0x9c);
        (*lin_vel)[0] = static_cast<f32>((*lin_vel)[0]) * blend;
        (*lin_vel)[1] = static_cast<f32>((*lin_vel)[1]) * blend;
        (*lin_vel)[2] = static_cast<f32>((*lin_vel)[2]) * blend;
    } else {
        (*lin_vel)[0] = static_cast<f32>((*lin_vel)[0]) * c_one;
        (*lin_vel)[1] = static_cast<f32>((*lin_vel)[1]) * c_one;
        (*lin_vel)[2] = static_cast<f32>((*lin_vel)[2]) * c_one;
        detail::writeField<u32>(this, 0x9c, c_one_bits);
    }

    botw::GuestLocal<std::array<be<u32>, 3>> actor_fwd{};
    (*actor_fwd)[0] = detail::readField<u32>(actor, 0x200);
    (*actor_fwd)[1] = detail::readField<u32>(actor, 0x210);
    (*actor_fwd)[2] = detail::readField<u32>(actor, 0x220);
    botw::abi::call<void>(0x0344a29cu, phys, actor_fwd.ptr());
    botw::abi::call<void>(0x0344a2b8u, phys, c_one);
    botw::abi::call<void>(0x0344a2c8u, phys, c_zero);

    botw::GuestLocal<detail::LocalStorage<0x30u>> mtx{};
    botw::abi::call<void>(0x0344e6a0u, phys, mtx.ptr());
    botw::abi::call<void>(0x03c6fe08u, mtx.ptr(), lin_vel.ptr(), lin_vel.ptr());

    const f32 pos_x = detail::readField<f32>(actor, 0x204);
    const f32 pos_z = detail::readField<f32>(actor, 0x224);
    const sead::Vector3f* target_pos = detail::ptrOf(mTargetPos_d);
    const f32 diff_x = static_cast<f32>(target_pos->x) - pos_x;
    const f32 diff_z = static_cast<f32>(target_pos->z) - pos_z;
    const f32 xz_sq = std::fmaf(diff_x, diff_x, diff_z * diff_z);
    const f32 c_three = detail::readGlobal<f32>(0x1008614cu);
    const f32 inv_xz = (xz_sq > c_zero) ? invSqrtSwimMove(xz_sq, c_rate_base, c_three) : c_zero;
    const f32 horiz_dist = inv_xz * xz_sq;

    const f32 as_turn = queryAsParamSwimMove(as_ctrl);
    const u32 opp_pos = !(as_turn < c_zero) ? 1u : 0u;
    botw::GuestLocal<std::array<be<f32>, 3>> diff_xz{};
    (*diff_xz)[0] = diff_x;
    (*diff_xz)[1] = c_zero;
    (*diff_xz)[2] = diff_z;
    const f32 angle =
        botw::abi::call<f32>(0x02322a28u, this, actor_fwd.ptr(), diff_xz.ptr(), opp_pos);

    botw::GuestLocal<std::array<be<f32>, 3>> neg_grav{};
    const f32 gx = -detail::readField<f32>(phys, 0x40);
    const f32 gy = -detail::readField<f32>(phys, 0x44);
    const f32 gz = -detail::readField<f32>(phys, 0x48);
    f32 g_sq = std::fmaf(gz, gz, std::fmaf(gx, gx, gy * gy));
    (*neg_grav)[0] = gx;
    (*neg_grav)[1] = gy;
    (*neg_grav)[2] = gz;
    if (g_sq > c_zero) {
        const f32 inv_g = invSqrtSwimMove(g_sq, c_rate_base, c_three);
        (*neg_grav)[0] = gx * inv_g;
        (*neg_grav)[1] = gy * inv_g;
        (*neg_grav)[2] = gz * inv_g;
        g_sq *= inv_g;
    }
    if (g_sq < detail::readGlobal<f32>(0x1008615cu)) {
        copyVec3WordsSwimMove(neg_grav.ptr(), detail::globalPtr(0x10549de8u));
    }

    const f32 speed_scale = botw::abi::call<f32>(0x02322dd4u, this, angle);
    (*lin_vel)[0] = static_cast<f32>((*lin_vel)[0]) * speed_scale;
    (*lin_vel)[1] = static_cast<f32>((*lin_vel)[1]) * speed_scale;
    (*lin_vel)[2] = static_cast<f32>((*lin_vel)[2]) * speed_scale;

    if (static_cast<f32>(*detail::ptrOf(mFinRadius_s)) > c_zero &&
        readFrameScaleSwimMove(0xc0) > c_zero) {
        const f32 max_spd = horiz_dist / readFrameScaleSwimMove(0xc0);
        const f32 vx = static_cast<f32>((*lin_vel)[0]);
        const f32 vy = static_cast<f32>((*lin_vel)[1]);
        const f32 vz = static_cast<f32>((*lin_vel)[2]);
        const f32 cur_sq = std::fmaf(vy, vy, vx * vx) + vz * vz;
        const f32 max_sq = max_spd * max_spd;
        if (cur_sq > max_sq && cur_sq > c_zero) {
            const f32 inv_cur = scaledInvSqrtSwimMove(cur_sq, max_spd, c_rate_base, c_three);
            (*lin_vel)[0] = vx * inv_cur;
            (*lin_vel)[1] = vy * inv_cur;
            (*lin_vel)[2] = vz * inv_cur;
        }
    }

    const f32 vx_final = static_cast<f32>((*lin_vel)[0]);
    const f32 vz_final = static_cast<f32>((*lin_vel)[2]);
    const f32 horiz_v_sq = vx_final * vx_final + vz_final * vz_final;
    const f32 c_norm_scale = detail::readGlobal<f32>(0x10086150u);
    const f32 horiz_v =
        ((horiz_v_sq > c_zero ? invSqrtSwimMove(horiz_v_sq, c_rate_base, c_three) : c_zero) *
         horiz_v_sq) *
        c_norm_scale;

    botw::GuestLocal<std::array<be<f32>, 3>> move_vec{};
    (*move_vec)[0] = std::bit_cast<f32>(static_cast<u32>((*actor_fwd)[0])) * horiz_v;
    (*move_vec)[1] = std::bit_cast<f32>(static_cast<u32>((*actor_fwd)[1])) * horiz_v;
    (*move_vec)[2] = std::bit_cast<f32>(static_cast<u32>((*actor_fwd)[2])) * horiz_v;

    if (in_water == 0u) {
        botw::abi::call<void>(0x02b16f24u, phys);
        const f32 mx = static_cast<f32>((*move_vec)[0]);
        const f32 mz = static_cast<f32>((*move_vec)[2]);
        const f32 m_sq = std::fmaf(mx, mx, mz * mz);
        const f32 m_len =
            (m_sq > c_zero ? invSqrtSwimMove(m_sq, c_rate_base, c_three) : c_zero) * m_sq;
        botw::abi::call<void>(0x03448b44u, phys, m_len);
    } else {
        const f32 weight = detail::readField<f32>(this, 0xa0);
        (*move_vec)[0] =
            std::fmaf(static_cast<f32>((*neg_grav)[0]), weight, static_cast<f32>((*move_vec)[0]));
        (*move_vec)[1] =
            std::fmaf(static_cast<f32>((*neg_grav)[1]), weight, static_cast<f32>((*move_vec)[1]));
        (*move_vec)[2] =
            std::fmaf(static_cast<f32>((*neg_grav)[2]), weight, static_cast<f32>((*move_vec)[2]));
        if (detail::readField<u8>(this, 0xa4) == 0u) {
            botw::abi::call<void>(0x02b16ef0u, phys);
        }
        botw::abi::call<void>(0x0344ae90u, phys, move_vec.ptr());
    }

    detail::writeField<u8>(this, 0xa4, static_cast<u8>(in_water));
    const f32 abs_angle = std::fabs(angle);
    const f32 fin_rotate = static_cast<f32>(*detail::ptrOf(mFinRotate_s));
    const u32 within_rot = (abs_angle < fin_rotate) ? 1u : 0u;
    const bool clamp_rot = detail::readBool(*detail::ptrOf(mIsClampRotVel_s));
    const f32 c_neg_one = detail::readGlobal<f32>(0x10086158u);
    const f32 c_clamp_max = detail::readGlobal<f32>(0x10086170u);

    if (!clamp_rot) {
        f32 rot_rate = static_cast<f32>((*ang_vel)[1]);
        if (within_rot != 0u) {
            rot_rate = ((angle >= 0.0f) ? c_one : c_neg_one) * fin_rotate;
        } else if (std::fabs(rot_rate) < c_clamp_max) {
            rot_rate = c_clamp_max * ((angle >= 0.0f) ? c_one : c_neg_one);
        }
        rot_rate *= botw::abi::call<f32>(0x02322e10u, this, angle);
        const f32 frame_scale = readFrameScaleSwimMove(0x3c);
        if (std::fabs(rot_rate * frame_scale) > c_rate_base) {
            rot_rate = angle / frame_scale;
        }
        (*ang_vel)[1] = rot_rate;
    }

    botw::GuestLocal<std::array<be<f32>, 3>> scaled_ang{};
    (*scaled_ang)[0] = static_cast<f32>((*ang_vel)[0]) * c_norm_scale;
    (*scaled_ang)[1] = static_cast<f32>((*ang_vel)[1]) * c_norm_scale;
    (*scaled_ang)[2] = static_cast<f32>((*ang_vel)[2]) * c_norm_scale;
    botw::abi::call<void>(0x0344afc8u, phys, scaled_ang.ptr());

    const f32 stick_x = queryAsParamSwimMove(as_ctrl);
    const f32 stick_gate = queryAsParamSwimMove(as_ctrl);
    const f32 c_small_thresh = detail::readGlobal<f32>(0x1008615cu);
    f32 smoothed_stick = c_zero;
    if (stick_gate < c_small_thresh) {
        detail::writeField<u32>(this, 0x74, c_zero_bits);
        detail::writeField<u32>(this, 0x70, c_zero_bits);
        detail::writeField<u32>(this, 0x6c, c_zero_bits);
        smoothed_stick = botw::abi::call<f32>(0x032f61dcu, detail::fieldPtr(this, 0x78), c_zero);
    } else {
        const f32 raw_in = (within_rot != 0u) ? (-queryAsParamSwimMove(as_ctrl))
                                              : (angle / detail::readField<f32>(this, 0x98));
        f32 clamped = botw::abi::call<f32>(0x032f5e4cu, detail::fieldPtr(this, 0x54), raw_in);
        if (clamped < c_neg_one) {
            clamped = c_neg_one;
        } else if (clamped > c_one) {
            clamped = c_one;
        }
        smoothed_stick = botw::abi::call<f32>(0x032f61dcu, detail::fieldPtr(this, 0x78), clamped);
    }

    const sead::Vector3f* add_stick = detail::ptrOf(mAddCalcStickX_s);
    const f32 add_x = static_cast<f32>(add_stick->x);
    const f32 add_y = static_cast<f32>(add_stick->y);
    const f32 add_z = static_cast<f32>(add_stick->z);

    f32 final_stick = smoothed_stick;
    if (within_rot != 0u && clamp_rot) {
        final_stick =
            smoothTowardsSwimMove(stick_x, smoothed_stick, detail::readGlobal<f32>(0x10086174u),
                                  c_low_target, c_eps_scale, c_one, c_zero);
    } else {
        final_stick = smoothTowardsSwimMove(stick_x, smoothed_stick, c_one - add_x, add_y, add_z,
                                            c_one, c_zero);
    }

    botw::abi::call<void>(0x03713060u, as_ctrl, 1u, 0u, final_stick);
    botw::abi::call<void>(0x03713060u, as_ctrl, 2u, 0u, c_one);

    if (botw::abi::call<u32>(0x02322528u, this) != 0u ||
        botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
        detail::setFinished(this);
    }
}

void NpcSwimMove::loadParams_() {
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
    getStaticParam(&mIsClampRotVel_s, "IsClampRotVel");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mAddCalcStickX_s, "AddCalcStickX");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool NpcSwimMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489e1cu, 0x10489e18u, 0x100860fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100860ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100860dcu>>(type);
}

void NpcSwimMove::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x104868f4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            u32 res_2 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c),
                                             detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_2);
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        if (res_3 == 0) {
            u32 res_4 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c),
                                             detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_4);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            u32 res_5 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c),
                                             detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_5);
            return;
        }
        u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0xb34);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xb34,
                                static_cast<u32>((val_6 & 0xefffffffu)));
        u32 res_7 =
            botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c), detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_7);
        return;
    } else {
        detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x1008612cu));
        if (detail::ptrOf(mActor) == nullptr) {
            u32 res_8 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c),
                                             detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_8);
            return;
        }
        u32 res_9 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        if (res_9 == 0) {
            u32 res_10 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c),
                                              detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_10);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            u32 res_11 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c),
                                              detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_11);
            return;
        }
        u32 val_12 = detail::readField<u32>(detail::ptrOf(mActor), 0xb34);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xb34,
                                static_cast<u32>((val_12 & 0xefffffffu)));
        u32 res_13 =
            botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c), detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_13);
        return;
    }
}

BOTW_EXPORT(0x02322e48, &NpcSwimMove::calc_);
BOTW_EXPORT(0x023247d4, &NpcSwimMove::leave_);
BOTW_EXPORT(0x02324884, &NpcSwimMove::loadParams_);
BOTW_EXPORT(0x02324f10, &NpcSwimMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
