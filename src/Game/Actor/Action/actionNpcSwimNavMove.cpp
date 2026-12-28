// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNpcSwimNavMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include <array>
#include <bit>
#include <cmath>

namespace uking::action {

namespace {

f32 invSqrtSwimNavMove(f32 value, f32 half, f32 three) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est * static_cast<f64>(half));
    return -std::fmaf(est_sq, value, -three) * half_est;
}

f32 scaledInvSqrtSwimNavMove(f32 value, f32 scale, f32 half, f32 three) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_scaled = static_cast<f32>(est * static_cast<f64>(scale)) * half;
    return -std::fmaf(est_sq, value, -three) * half_scaled;
}

f32 readFrameScaleSwimNavMove(s32 base_offset) {
    void* world_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x020077c4u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const s32 offset = base_offset + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    return detail::readField<f32>(detail::readPtr(world_mgr, offset), 0x0);
}

f32 smoothTowardsSwimNavMove(f32 current, f32 target, f32 rate_base, f32 max_rate, f32 min_rate,
                             f32 one, f32 zero, bool target_is_negate = false) {
    const f32 k =
        one - botw::abi::call<f32>(0x0421067cu, rate_base, readFrameScaleSwimNavMove(0xc0));
    const f32 max_step = max_rate * readFrameScaleSwimNavMove(0xc0);
    const f32 min_step = min_rate * readFrameScaleSwimNavMove(0xc0);
    const f32 diff = target_is_negate ? (-current) : (target - current);
    const f32 abs_diff = std::fabs(diff);
    if (!(abs_diff > min_step)) {
        return target;
    }
    const f32 step = abs_diff * k;
    if (step > max_step) {
        return !(diff < zero) ? (current + max_step) : (current - max_step);
    }
    if (!(step < min_step)) {
        return std::fmaf(diff, k, current);
    }
    return !(diff < zero) ? (current + min_step) : (current - min_step);
}

f32 queryAsParamSwimNavMove(void* as_ctrl) {
    botw::GuestLocal<std::array<be<u32>, 2>> key_pair{};
    (*key_pair)[0] = detail::readGlobal<u32>(0x10086350u);
    (*key_pair)[1] = detail::readGlobal<u32>(0x10086354u);
    return botw::abi::call<f32>(0x03712f44u, as_ctrl, 1u, key_pair.ptr(), 0u);
}

void copyVec3WordsSwimNavMove(void* dst, const void* src, s32 src_off = 0) {
    detail::writeField<u32>(dst, 0x0, detail::readField<u32>(src, src_off));
    detail::writeField<u32>(dst, 0x4, detail::readField<u32>(src, src_off + 4));
    detail::writeField<u32>(dst, 0x8, detail::readField<u32>(src, src_off + 8));
}

} // namespace

bool NpcSwimNavMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489e24u, 0x10489e20u, 0x100863b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881d4u, 0x104881d0u, 0x100863a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10086388u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10086378u>>(type);
}

void NpcSwimNavMove::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::writeField<u32>(this, 0xac, detail::readGlobal<u32>(0x100863f0u));
    mFlags.set(ksys::act::ai::ActionBase::Flag_Changeable);

    void* actor = detail::ptrOf(mActor);
    void* comp = botw::abi::call<void*>(0x037966a8u, actor);
    if (comp == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x02b6157cu, detail::fieldPtr(this, 0xb8), comp);
    if (detail::readField<f32>(comp, 0x1cc) > static_cast<f32>(*detail::ptrOf(mInWaterDepth_s))) {
        detail::writeField<u8>(this, 0xb4, 1u);
        botw::abi::call<void>(0x02b16ef0u, comp);
    } else {
        detail::writeField<u8>(this, 0xb4, 0u);
        botw::abi::call<void>(0x02b16f24u, comp);
    }

    if (detail::readGlobal<u32>(0x104868f4u) == 0u) {
        detail::writeGlobal<u32>(0x104868f4u, 1u);
        detail::writeGlobal<u32>(0x104868f8u, 0x100863d8u);
    }
    void* npc_actor = nullptr;
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104868f8u)) != 0u) {
        npc_actor = actor;
        if (npc_actor != nullptr) {
            detail::writeField<u32>(npc_actor, 0xb34,
                                    detail::readField<u32>(npc_actor, 0xb34) | 0x10000000u);
        }
    }

    detail::writeField<f32>(this, 0xb0,
                            detail::readField<f32>(detail::ptrOf(mActor), 0x260) *
                                detail::readGlobal<f32>(0x100863fcu));
    if (botw::abi::call<u32>(0x02325228u, this) != 0u) {
        detail::setFinished(this);
        return;
    }

    const u32 zero_bits = detail::readGlobal<u32>(0x100863e8u);
    const f32 zero_f = std::bit_cast<f32>(zero_bits);
    f32 dist_val;
    if (npc_actor == nullptr) {
        dist_val = detail::readGlobal<f32>(0x100863ecu);
    } else {
        const u32 varg = detail::vcallAt<u32>(this, 0x0c, 0x11c);
        dist_val = botw::abi::call<f32>(0x0202c418u, npc_actor, varg);
        if (!(dist_val > zero_f)) {
            dist_val = detail::readGlobal<f32>(0x100863ecu);
        }
    }

    detail::writeField<u32>(this, 0x7c, zero_bits);
    detail::writeField<u32>(this, 0x80, zero_bits);
    detail::writeField<f32>(this, 0xa8, dist_val);
    detail::writeField<u32>(this, 0x8c, zero_bits);
    detail::writeField<u32>(this, 0x84, zero_bits);

    if (void* as_ctrl = detail::readPtr(actor, 0x394); as_ctrl != nullptr) {
        const f32 fx = detail::readField<f32>(actor, 0x200);
        const f32 fz = detail::readField<f32>(actor, 0x220);
        const f32 f_sq = std::fmaf(fx, fx, fz * fz);
        botw::GuestLocal<sead::Vector3f> dir_front{};
        dir_front->x = fx;
        dir_front->y = zero_f;
        dir_front->z = fz;
        if (f_sq > zero_f) {
            const f32 inv = detail::invSqrt(f_sq);
            dir_front->x = fx * inv;
            dir_front->y = zero_f * inv;
            dir_front->z = fz * inv;
        }

        const sead::Vector3f* target_pos = detail::ptrOf(mTargetPos_d);
        const f32 dx = static_cast<f32>(target_pos->x) - detail::readField<f32>(actor, 0x204);
        const f32 dz = static_cast<f32>(target_pos->z) - detail::readField<f32>(actor, 0x224);
        const f32 t_sq = std::fmaf(dx, dx, dz * dz);
        botw::GuestLocal<sead::Vector3f> dir_target{};
        dir_target->x = dx;
        dir_target->y = zero_f;
        dir_target->z = dz;
        if (t_sq > zero_f) {
            const f32 inv = detail::invSqrt(t_sq);
            dir_target->x = dx * inv;
            dir_target->y = zero_f * inv;
            dir_target->z = dz * inv;
        }

        botw::GuestLocal<sead::Vector3f> axis{};
        botw::GuestLocal<be<f32>> angle{};
        botw::abi::call<void>(0x037cd9b8u, axis.ptr(), angle.ptr(), dir_front.ptr(),
                              dir_target.ptr(), detail::globalPtr(0x10549de8u));
        const f32 stick_val = (static_cast<f32>(*angle) * detail::readGlobal<f32>(0x10086400u)) *
                              static_cast<f32>(axis->y);
        botw::abi::call<void>(0x03713060u, as_ctrl, 9u, 0u, stick_val);
    }

    detail::vcallAt<void>(this, 0x0c, 0x114);
    botw::abi::call<void>(0x0311638cu, this, params);
    void* nav_obj = detail::vcallAt<void*>(actor, 0xe8, 0x16c);
    if (detail::readGlobal<u32>(0x1046fe50u) == 0u) {
        detail::setFailed(this);
        return;
    }
    if (nav_obj == nullptr) {
        return;
    }

    const u32 lim_bits = detail::readGlobal<u32>(0x10086404u);
    const f32 lim_f = std::bit_cast<f32>(lim_bits);
    void* nav_vptr = detail::readPtr(nav_obj, 0x04);
    void* nav_sub = detail::readPtr(nav_vptr, 0x78);
    if (!(lim_f < detail::readField<f32>(nav_sub, 0x08))) {
        void* lock_ptr = detail::fieldPtr(nav_obj, 0x198);
        botw::abi::call<void>(0x030bb668u, lock_ptr);
        detail::writeField<u32>(nav_obj, 0x274, lim_bits);
        detail::writeField<u32>(nav_obj, 0x1d4, detail::readField<u32>(nav_obj, 0x1d4) | 0x800u);
        botw::abi::call<void>(0x030bb69cu, lock_ptr);
    }

    botw::GuestLocal<sead::Vector3f> actor_front_vec{};
    detail::writeField<u32>(actor_front_vec.ptr(), 0x0, detail::readField<u32>(actor, 0x200));
    detail::writeField<u32>(actor_front_vec.ptr(), 0x4, detail::readField<u32>(actor, 0x210));
    detail::writeField<u32>(actor_front_vec.ptr(), 0x8, detail::readField<u32>(actor, 0x220));
    botw::abi::call<void>(0x03467cfcu, nav_obj, actor_front_vec.ptr());
    botw::abi::call<void>(0x03467784u, nav_obj, static_cast<f32>(*detail::ptrOf(mFinRadius_s)));
    detail::writeField<u32>(nav_obj, 0x284, detail::readGlobal<u32>(0x10086408u));
    detail::writeField<u32>(nav_obj, 0x288, detail::readGlobal<u32>(0x1008640cu));
}

void NpcSwimNavMove::calc_() {
    botw::abi::call<void>(0x02325a98u, this);
    botw::abi::call<void>(0x031164c8u, this);

    void* actor = detail::ptrOf(mActor);
    void* phys = botw::abi::call<void*>(0x037966a8u, actor);
    void* nav_obj = detail::vcallAt<void*>(actor, 0xe8, 0x16c);
    if (phys == nullptr) {
        detail::setFailed(this);
        return;
    }
    void* as_ctrl = detail::readPtr(actor, 0x394);
    if (as_ctrl == nullptr) {
        detail::setFailed(this);
        return;
    }

    const u32 c_one_bits = detail::readGlobal<u32>(0x100863f0u);
    const f32 c_one = std::bit_cast<f32>(c_one_bits);
    const u32 c_zero_bits = detail::readGlobal<u32>(0x100863e8u);
    const f32 c_zero = std::bit_cast<f32>(c_zero_bits);
    const f32 c_half = detail::readGlobal<f32>(0x100863f4u);
    const f32 c_min_rate = detail::readGlobal<f32>(0x10086420u);
    const f32 c_low_target = detail::readGlobal<f32>(0x10086424u);
    const f32 cur_depth = detail::readField<f32>(phys, 0x1cc);

    u32 in_water = 0u;
    f32 target_blend = c_low_target;
    if (detail::readField<u8>(this, 0xb4) != 0u) {
        if (cur_depth > c_zero) {
            in_water = 1u;
            target_blend = c_one;
        }
    } else {
        const f32 in_depth = static_cast<f32>(*detail::ptrOf(mInWaterDepth_s));
        const f32 float_depth = static_cast<f32>(*detail::ptrOf(mFloatDepth_s));
        if (cur_depth > std::fmaf(float_depth, c_half, in_depth)) {
            in_water = 1u;
            target_blend = c_one;
        }
    }

    const f32 cur_blend = detail::readField<f32>(this, 0xac);
    detail::writeField<f32>(this, 0xac,
                            smoothTowardsSwimNavMove(cur_blend, target_blend, c_half, c_half,
                                                     c_min_rate, c_one, c_zero));

    botw::GuestLocal<std::array<be<u32>, 3>> actor_fwd_words{};
    (*actor_fwd_words)[0] = detail::readField<u32>(actor, 0x200);
    (*actor_fwd_words)[1] = detail::readField<u32>(actor, 0x210);
    (*actor_fwd_words)[2] = detail::readField<u32>(actor, 0x220);

    const f32 c_three = detail::readGlobal<f32>(0x100863f8u);
    const f32 c_small_thresh = detail::readGlobal<f32>(0x10086414u);
    const f32 c_stick_rate_base = detail::readGlobal<f32>(0x10086430u);

    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u || nav_obj == nullptr ||
        detail::readField<u32>(nav_obj, 0x0c) == 0u) {
        botw::abi::call<void>(0x0344a29cu, phys, actor_fwd_words.ptr());
        botw::abi::call<void>(0x0344a2b8u, phys, c_one);
        botw::abi::call<void>(0x0344a2c8u, phys, c_zero);

        botw::GuestLocal<std::array<be<f32>, 3>> neg_grav{};
        const f32 gx = -detail::readField<f32>(phys, 0x40);
        const f32 gy = -detail::readField<f32>(phys, 0x44);
        const f32 gz = -detail::readField<f32>(phys, 0x48);
        f32 g_sq = std::fmaf(gz, gz, std::fmaf(gx, gx, gy * gy));
        (*neg_grav)[0] = gx;
        (*neg_grav)[1] = gy;
        (*neg_grav)[2] = gz;
        if (g_sq > c_zero) {
            const f32 inv_g = invSqrtSwimNavMove(g_sq, c_half, c_three);
            (*neg_grav)[0] = gx * inv_g;
            (*neg_grav)[1] = gy * inv_g;
            (*neg_grav)[2] = gz * inv_g;
            g_sq *= inv_g;
        }
        if (g_sq < c_small_thresh) {
            copyVec3WordsSwimNavMove(neg_grav.ptr(), detail::globalPtr(0x10549de8u));
        }

        botw::GuestLocal<std::array<be<f32>, 3>> move_vec{};
        copyVec3WordsSwimNavMove(move_vec.ptr(), detail::globalPtr(0x10549dd0u));
        if (in_water == 0u) {
            botw::abi::call<void>(0x02b16f24u, phys);
            const f32 mx = static_cast<f32>((*move_vec)[0]);
            const f32 mz = static_cast<f32>((*move_vec)[2]);
            const f32 m_sq = std::fmaf(mx, mx, mz * mz);
            const f32 m_len =
                (m_sq > c_zero ? invSqrtSwimNavMove(m_sq, c_half, c_three) : c_zero) * m_sq;
            botw::abi::call<void>(0x03448b44u, phys, m_len);
        } else {
            const f32 weight = detail::readField<f32>(this, 0xb0);
            (*move_vec)[0] = std::fmaf(weight, static_cast<f32>((*neg_grav)[0]),
                                       static_cast<f32>((*move_vec)[0]));
            (*move_vec)[1] = std::fmaf(weight, static_cast<f32>((*neg_grav)[1]),
                                       static_cast<f32>((*move_vec)[1]));
            (*move_vec)[2] = std::fmaf(weight, static_cast<f32>((*neg_grav)[2]),
                                       static_cast<f32>((*move_vec)[2]));
            if (detail::readField<u8>(this, 0xb4) == 0u) {
                botw::abi::call<void>(0x02b16ef0u, phys);
            }
            botw::abi::call<void>(0x0344ae90u, phys, move_vec.ptr());
        }

        detail::writeField<u8>(this, 0xb4, static_cast<u8>(in_water));
        botw::abi::call<void>(0x0344afc8u, phys, detail::globalPtr(0x10549dd0u));
        const f32 stick_x = queryAsParamSwimNavMove(as_ctrl);
        const f32 final_stick = smoothTowardsSwimNavMove(
            stick_x, c_zero, c_stick_rate_base, c_low_target, c_min_rate, c_one, c_zero, true);
        botw::abi::call<void>(0x03713060u, as_ctrl, 1u, 0u, final_stick);
        if (botw::abi::call<u32>(0x02325228u, this) != 0u) {
            detail::setFinished(this);
        }
        return;
    }

    botw::abi::call<void>(0x0344a29cu, phys, actor_fwd_words.ptr());
    botw::abi::call<void>(0x0344a2b8u, phys, c_one);
    botw::abi::call<void>(0x0344a2c8u, phys, c_zero);

    botw::GuestLocal<std::array<be<f32>, 3>> lin_vel{};
    copyVec3WordsSwimNavMove(lin_vel.ptr(), botw::abi::call<void*>(0x0370eda4u, as_ctrl));
    botw::GuestLocal<std::array<be<f32>, 3>> ang_vel{};
    copyVec3WordsSwimNavMove(ang_vel.ptr(), botw::abi::call<void*>(0x0370edecu, as_ctrl));

    const f32 blend_now = detail::readField<f32>(this, 0xac);
    if (botw::abi::call<u32>(0x03798bfcu, actor) != 0u) {
        const f32 actor_scale = detail::readField<f32>(detail::ptrOf(mActor), 0x530);
        (*lin_vel)[0] = (static_cast<f32>((*lin_vel)[0]) * actor_scale) * blend_now;
        (*lin_vel)[1] = (static_cast<f32>((*lin_vel)[1]) * actor_scale) * blend_now;
        (*lin_vel)[2] = (static_cast<f32>((*lin_vel)[2]) * actor_scale) * blend_now;
    } else {
        (*lin_vel)[0] = static_cast<f32>((*lin_vel)[0]) * blend_now;
        (*lin_vel)[1] = static_cast<f32>((*lin_vel)[1]) * blend_now;
        (*lin_vel)[2] = static_cast<f32>((*lin_vel)[2]) * blend_now;
    }

    botw::GuestLocal<std::array<u8, 0x30u>> mtx{};
    botw::abi::call<void>(0x0344e6a0u, phys, mtx.ptr());
    botw::abi::call<void>(0x03c6fe08u, mtx.ptr(), lin_vel.ptr(), lin_vel.ptr());

    void* nav_lock = detail::fieldPtr(nav_obj, 0x198);
    botw::GuestLocal<std::array<be<f32>, 3>> nav_dir{};
    botw::abi::call<void>(0x030bb668u, nav_lock);
    copyVec3WordsSwimNavMove(nav_dir.ptr(), nav_obj, 0x1fc);
    botw::abi::call<void>(0x030bb69cu, nav_lock);

    botw::GuestLocal<std::array<be<f32>, 3>> nav_delta{};
    botw::abi::call<void>(0x030bb668u, nav_lock);
    copyVec3WordsSwimNavMove(nav_delta.ptr(), nav_obj, 0x1f0);
    botw::abi::call<void>(0x030bb69cu, nav_lock);

    (*nav_dir)[1] = c_zero;
    const f32 ndx = static_cast<f32>((*nav_dir)[0]);
    const f32 ndy = static_cast<f32>((*nav_dir)[1]);
    const f32 ndz = static_cast<f32>((*nav_dir)[2]);
    const f32 nd_sq = std::fmaf(ndz, ndz, std::fmaf(ndx, ndx, ndy * ndy));
    if (nd_sq > c_zero) {
        const f32 inv_nd = invSqrtSwimNavMove(nd_sq, c_half, c_three);
        (*nav_dir)[0] = ndx * inv_nd;
        (*nav_dir)[1] = ndy * inv_nd;
        (*nav_dir)[2] = ndz * inv_nd;
    }

    const f32 dlx = static_cast<f32>((*nav_delta)[0]);
    const f32 dlz = static_cast<f32>((*nav_delta)[2]);
    const f32 dl_xz_sq = std::fmaf(dlx, dlx, dlz * dlz);
    const f32 inv_dl = (dl_xz_sq > c_zero) ? invSqrtSwimNavMove(dl_xz_sq, c_half, c_three) : c_zero;
    const f32 horiz_dist = inv_dl * dl_xz_sq;

    const f32 as_turn = queryAsParamSwimNavMove(as_ctrl);
    const u32 opp_pos = !(as_turn < c_zero) ? 1u : 0u;
    botw::GuestLocal<std::array<be<u32>, 3>> fwd_copy{};
    copyVec3WordsSwimNavMove(fwd_copy.ptr(), actor_fwd_words.ptr());
    botw::GuestLocal<std::array<be<f32>, 3>> dir_copy{};
    copyVec3WordsSwimNavMove(dir_copy.ptr(), nav_dir.ptr());
    const f32 angle =
        botw::abi::call<f32>(0x02325818u, this, fwd_copy.ptr(), dir_copy.ptr(), opp_pos);

    botw::GuestLocal<std::array<be<f32>, 3>> neg_grav{};
    const f32 gx = -detail::readField<f32>(phys, 0x40);
    const f32 gy = -detail::readField<f32>(phys, 0x44);
    const f32 gz = -detail::readField<f32>(phys, 0x48);
    f32 g_sq = std::fmaf(gz, gz, std::fmaf(gx, gx, gy * gy));
    (*neg_grav)[0] = gx;
    (*neg_grav)[1] = gy;
    (*neg_grav)[2] = gz;
    if (g_sq > c_zero) {
        const f32 inv_g = invSqrtSwimNavMove(g_sq, c_half, c_three);
        (*neg_grav)[0] = gx * inv_g;
        (*neg_grav)[1] = gy * inv_g;
        (*neg_grav)[2] = gz * inv_g;
        g_sq *= inv_g;
    }
    if (g_sq < c_small_thresh) {
        copyVec3WordsSwimNavMove(neg_grav.ptr(), detail::globalPtr(0x10549de8u));
    }

    const f32 speed_scale = botw::abi::call<f32>(0x02325bc4u, this, angle);
    (*lin_vel)[0] = static_cast<f32>((*lin_vel)[0]) * speed_scale;
    (*lin_vel)[1] = static_cast<f32>((*lin_vel)[1]) * speed_scale;
    (*lin_vel)[2] = static_cast<f32>((*lin_vel)[2]) * speed_scale;

    if (static_cast<f32>(*detail::ptrOf(mFinRadius_s)) > c_zero) {
        botw::abi::call<void>(0x030bb668u, nav_lock);
        const u8 nav_flag = detail::readField<u8>(nav_obj, 0x248);
        botw::abi::call<void>(0x030bb69cu, nav_lock);
        if (nav_flag != 0u && readFrameScaleSwimNavMove(0xc0) > c_zero) {
            const f32 max_spd = horiz_dist / readFrameScaleSwimNavMove(0xc0);
            const f32 vx = static_cast<f32>((*lin_vel)[0]);
            const f32 vy = static_cast<f32>((*lin_vel)[1]);
            const f32 vz = static_cast<f32>((*lin_vel)[2]);
            const f32 cur_sq = std::fmaf(vy, vy, vx * vx) + vz * vz;
            const f32 max_sq = max_spd * max_spd;
            if (cur_sq > max_sq && cur_sq > c_zero) {
                const f32 inv_cur = scaledInvSqrtSwimNavMove(cur_sq, max_spd, c_half, c_three);
                (*lin_vel)[0] = vx * inv_cur;
                (*lin_vel)[1] = vy * inv_cur;
                (*lin_vel)[2] = vz * inv_cur;
            }
        }
    }

    const f32 vx_final = static_cast<f32>((*lin_vel)[0]);
    const f32 vz_final = static_cast<f32>((*lin_vel)[2]);
    const f32 horiz_v_sq = vx_final * vx_final + vz_final * vz_final;
    const f32 c_norm_scale = detail::readGlobal<f32>(0x100863fcu);
    const f32 horiz_v =
        ((horiz_v_sq > c_zero ? invSqrtSwimNavMove(horiz_v_sq, c_half, c_three) : c_zero) *
         horiz_v_sq) *
        c_norm_scale;

    botw::GuestLocal<std::array<be<f32>, 3>> move_vec{};
    (*move_vec)[0] = std::bit_cast<f32>(static_cast<u32>((*actor_fwd_words)[0])) * horiz_v;
    (*move_vec)[1] = std::bit_cast<f32>(static_cast<u32>((*actor_fwd_words)[1])) * horiz_v;
    (*move_vec)[2] = std::bit_cast<f32>(static_cast<u32>((*actor_fwd_words)[2])) * horiz_v;

    if (in_water == 0u) {
        botw::abi::call<void>(0x02b16f24u, phys);
        const f32 mx = static_cast<f32>((*move_vec)[0]);
        const f32 mz = static_cast<f32>((*move_vec)[2]);
        const f32 m_sq = std::fmaf(mx, mx, mz * mz);
        const f32 m_len =
            (m_sq > c_zero ? invSqrtSwimNavMove(m_sq, c_half, c_three) : c_zero) * m_sq;
        botw::abi::call<void>(0x03448b44u, phys, m_len);
    } else {
        const f32 weight = detail::readField<f32>(this, 0xb0);
        (*move_vec)[0] =
            std::fmaf(weight, static_cast<f32>((*neg_grav)[0]), static_cast<f32>((*move_vec)[0]));
        (*move_vec)[1] =
            std::fmaf(weight, static_cast<f32>((*neg_grav)[1]), static_cast<f32>((*move_vec)[1]));
        (*move_vec)[2] =
            std::fmaf(weight, static_cast<f32>((*neg_grav)[2]), static_cast<f32>((*move_vec)[2]));
        if (detail::readField<u8>(this, 0xb4) == 0u) {
            botw::abi::call<void>(0x02b16ef0u, phys);
        }
        botw::abi::call<void>(0x0344ae90u, phys, move_vec.ptr());
    }

    detail::writeField<u8>(this, 0xb4, static_cast<u8>(in_water));

    u32 within_rot = 0u;
    const f32 c_neg_one = detail::readGlobal<f32>(0x10086410u);
    if (!(static_cast<f32>((*nav_dir)[0]) == c_zero && static_cast<f32>((*nav_dir)[2]) == c_zero)) {
        const f32 abs_angle = std::fabs(angle);
        const f32 fin_rotate = static_cast<f32>(*detail::ptrOf(mFinRotate_s));
        if (abs_angle < fin_rotate) {
            within_rot = 1u;
        }
        if (detail::readBool(*detail::ptrOf(mIsClampRotVel_s))) {
            const f32 c_clamp_max = detail::readGlobal<f32>(0x10086428u);
            f32 rot_rate = static_cast<f32>((*ang_vel)[1]);
            if (within_rot != 0u) {
                rot_rate = ((angle >= 0.0f) ? c_one : c_neg_one) * fin_rotate;
            } else if (std::fabs(rot_rate) < c_clamp_max) {
                rot_rate = c_clamp_max * ((angle >= 0.0f) ? c_one : c_neg_one);
            }
            rot_rate *= botw::abi::call<f32>(0x02325c00u, this, angle);
            const f32 frame_scale = readFrameScaleSwimNavMove(0x3c);
            if (std::fabs(rot_rate * frame_scale) > abs_angle) {
                rot_rate = angle / frame_scale;
            }
            (*ang_vel)[1] = rot_rate;
        }
        if (abs_angle < detail::readGlobal<f32>(0x1008642cu)) {
            within_rot = 1u;
            (*ang_vel)[1] = c_zero;
        }
    }

    botw::GuestLocal<std::array<be<f32>, 3>> scaled_ang{};
    (*scaled_ang)[0] = static_cast<f32>((*ang_vel)[0]) * c_norm_scale;
    (*scaled_ang)[1] = static_cast<f32>((*ang_vel)[1]) * c_norm_scale;
    (*scaled_ang)[2] = static_cast<f32>((*ang_vel)[2]) * c_norm_scale;
    botw::abi::call<void>(0x0344afc8u, phys, scaled_ang.ptr());

    const f32 stick_x = queryAsParamSwimNavMove(as_ctrl);
    (void)queryAsParamSwimNavMove(as_ctrl);

    f32 smoothed_stick = c_zero;
    if (horiz_dist < c_small_thresh) {
        detail::writeField<u32>(this, 0x84, c_zero_bits);
        detail::writeField<u32>(this, 0x80, c_zero_bits);
        detail::writeField<u32>(this, 0x7c, c_zero_bits);
        smoothed_stick = botw::abi::call<f32>(0x032f61dcu, detail::fieldPtr(this, 0x88), c_zero);
    } else {
        const f32 raw_in = (within_rot != 0u) ? (-queryAsParamSwimNavMove(as_ctrl))
                                              : (angle / detail::readField<f32>(this, 0xa8));
        f32 clamped = botw::abi::call<f32>(0x032f5e4cu, detail::fieldPtr(this, 0x64), raw_in);
        if (clamped < c_neg_one) {
            clamped = c_neg_one;
        } else if (clamped > c_one) {
            clamped = c_one;
        }
        smoothed_stick = botw::abi::call<f32>(0x032f61dcu, detail::fieldPtr(this, 0x88), clamped);
    }

    const sead::Vector3f* add_stick = detail::ptrOf(mAddCalcStickX_s);
    const f32 add_x = static_cast<f32>(add_stick->x);
    const f32 add_y = static_cast<f32>(add_stick->y);
    const f32 add_z = static_cast<f32>(add_stick->z);

    f32 final_stick = smoothed_stick;
    if (within_rot != 0u && detail::readBool(*detail::ptrOf(mIsClampRotVel_s))) {
        final_stick = smoothTowardsSwimNavMove(stick_x, smoothed_stick, c_stick_rate_base,
                                               c_low_target, c_min_rate, c_one, c_zero);
    } else {
        final_stick = smoothTowardsSwimNavMove(stick_x, smoothed_stick, c_one - add_x, add_y, add_z,
                                               c_one, c_zero);
    }

    botw::abi::call<void>(0x03713060u, as_ctrl, 1u, 0u, final_stick);
    botw::abi::call<void>(0x03713060u, as_ctrl, 2u, 0u, c_one);

    if (botw::abi::call<u32>(0x02325228u, this) != 0u) {
        detail::setFinished(this);
    }
}

void NpcSwimNavMove::loadParams_() {
    botw::abi::call<void>(0x03116c8cu, this);
    getStaticParam(&mUpdateTargetPosInterval_s, "UpdateTargetPosInterval");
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

BOTW_EXPORT(0x0232532c, &NpcSwimNavMove::enter_);
BOTW_EXPORT(0x02325c38, &NpcSwimNavMove::calc_);
BOTW_EXPORT(0x023276c0, &NpcSwimNavMove::loadParams_);
BOTW_EXPORT(0x02327e10, &NpcSwimNavMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
