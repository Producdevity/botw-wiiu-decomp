// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionJumpAttack.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct JumpAttackOffParam {
    be<u32> field00{};
    be<u32> field04{};
    be<f32> field08{};
    be<f32> field0c{};
    be<s32> field10{};
    u8 flag14{};
    BOTW_PAD(0x15, 0x03);
    be<u32> field18{};
    be<u32> field1c{};
    be<u32> field20{};
    be<u32> field24{};
    u8 flag28{};
    BOTW_PAD(0x29, 0x03);
};
BOTW_CHECK_SIZE(JumpAttackOffParam, 0x2c);

f32 invSqrtStep(f32 x, u32 three_addr, u32 half_addr) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est) * detail::readGlobal<f32>(half_addr);
    return std::fmaf(-est_sq, x, detail::readGlobal<f32>(three_addr)) * half_est;
}

void finishJumpAttackEnter(JumpAttack* self, void* phys, f32 one) {
    botw::abi::call<void>(0x03793fccu, detail::fieldPtr(self, 0x48));
    botw::abi::call<void>(0x0344a2b8u, phys, one);

    void* actor = detail::readPtr(self, 0x0);
    botw::GuestLocal<std::array<be<u32>, 3>> forward_buf{};
    (*forward_buf)[0] = detail::readField<u32>(actor, 0x200);
    (*forward_buf)[1] = detail::readField<u32>(actor, 0x210);
    (*forward_buf)[2] = detail::readField<u32>(actor, 0x220);
    botw::abi::call<void>(0x02b63230u, phys, forward_buf.ptr());
    botw::abi::call<void>(0x0344a3e8u, phys, 1u);

    const f32 speed_arg = detail::readField<f32>(self, 0x48) * detail::readGlobal<f32>(0x10073cf0u);
    const f32 height_arg = detail::readField<f32>(detail::readPtr(self, 0x1c), 0x0);
    detail::vcallAt<void>(self, 0x0c, 0x104, speed_arg, height_arg);

    detail::writeField<u8>(self, 0x64, 1u);
    botw::abi::call<void>(0x0294f720u, detail::readPtr(self, 0x0), 4u,
                          detail::fieldPtr(self, 0x30));
}

[[maybe_unused]] void action_JumpAttack_enter_022baab8(JumpAttack* self) {
    void* init_actor = detail::readPtr(self, 0x0);
    detail::writeField<u8>(self, 0x64, 0u);
    void* phys = botw::abi::call<void*>(0x037966a8u, init_actor);
    if (phys == nullptr) {
        return;
    }

    const f32 anim_blend = detail::readGlobal<f32>(0x10073cd8u);
    botw::abi::call<void>(0x037946f0u, self, detail::globalPtr(0x10073cf4u), 0u, 0u, 0u,
                          anim_blend);

    f32 gx = std::bit_cast<f32>(detail::readField<u32>(phys, 0x40) ^ 0x80000000u);
    f32 gy = std::bit_cast<f32>(detail::readField<u32>(phys, 0x44) ^ 0x80000000u);
    f32 gz = std::bit_cast<f32>(detail::readField<u32>(phys, 0x48) ^ 0x80000000u);
    f32 g_len = std::fmaf(gz, gz, std::fmaf(gx, gx, gy * gy));

    const f32 zero = detail::readGlobal<f32>(0x10073cd4u);
    const f32 half = detail::readGlobal<f32>(0x10073cdcu);
    if (g_len > zero) {
        const f32 inv = invSqrtStep(g_len, 0x10073ce0u, 0x10073cdcu);
        gx *= inv;
        gy *= inv;
        gz *= inv;
        g_len *= inv;
    }

    u32 up_x_bits = std::bit_cast<u32>(gx);
    u32 up_y_bits = std::bit_cast<u32>(gy);
    u32 up_z_bits = std::bit_cast<u32>(gz);
    if (g_len < detail::readGlobal<f32>(0x10073ce4u)) {
        up_x_bits = detail::readGlobal<u32>(0x10549de8u);
        up_y_bits = detail::readGlobal<u32>(0x10549decu);
        up_z_bits = detail::readGlobal<u32>(0x10549df0u);
    }

    botw::GuestLocal<std::array<be<u32>, 3>> up_dir{};
    (*up_dir)[0] = up_x_bits;
    (*up_dir)[1] = up_y_bits;
    (*up_dir)[2] = up_z_bits;

    void* actor = detail::readPtr(self, 0x0);
    const u32 pos_x_bits = detail::readField<u32>(actor, 0x204);
    const u32 pos_y_bits = detail::readField<u32>(actor, 0x214);
    const u32 pos_z_bits = detail::readField<u32>(actor, 0x224);
    const f32 pos_x = std::bit_cast<f32>(pos_x_bits);
    const f32 pos_y = std::bit_cast<f32>(pos_y_bits);
    const f32 pos_z = std::bit_cast<f32>(pos_z_bits);

    void* target_ptr = detail::readPtr(self, 0x14);
    botw::GuestLocal<sead::Vector3f> to_target{};
    to_target->x = detail::readField<f32>(target_ptr, 0x0) - pos_x;
    to_target->y = detail::readField<f32>(target_ptr, 0x4) - pos_y;
    to_target->z = detail::readField<f32>(target_ptr, 0x8) - pos_z;
    botw::abi::call<void>(0x037cfcc4u, to_target.ptr(), to_target.ptr(), up_dir.ptr());

    f32 tx = static_cast<f32>(to_target->x);
    f32 ty = static_cast<f32>(to_target->y);
    f32 tz = static_cast<f32>(to_target->z);
    f32 dist = std::fmaf(tz, tz, std::fmaf(tx, tx, ty * ty));
    if (dist > zero) {
        const f32 inv = invSqrtStep(dist, 0x10073ce0u, 0x10073cdcu);
        tx *= inv;
        ty *= inv;
        tz *= inv;
        dist *= inv;
    }

    const s32 weapon_idx = detail::readField<s32>(detail::readPtr(self, 0x18), 0x0);
    const f32 reach = botw::abi::call<f32>(0x02b6bce4u, detail::readPtr(self, 0x0), weapon_idx);
    const f32 one = detail::readGlobal<f32>(0x10073ce8u);

    detail::writeField<u32>(self, 0x58, pos_x_bits);
    detail::writeField<u32>(self, 0x5c, pos_y_bits);
    detail::writeField<u32>(self, 0x60, pos_z_bits);

    if (dist - reach < one) {
        const u32 zero_bits = detail::readGlobal<u32>(0x10073cd4u);
        detail::writeField<u32>(self, 0x48, zero_bits);
        detail::writeField<u32>(self, 0x4c, zero_bits);
        detail::writeField<u32>(self, 0x54, detail::readGlobal<u32>(0x10073cd8u));
        finishJumpAttackEnter(self, phys, one);
        return;
    }

    void* target_ptr_b = detail::readPtr(self, 0x14);
    botw::GuestLocal<sead::Vector3f> dir_to_target{};
    dir_to_target->x = detail::readField<f32>(target_ptr_b, 0x0) - pos_x;
    dir_to_target->y = detail::readField<f32>(target_ptr_b, 0x4) - pos_y;
    dir_to_target->z = detail::readField<f32>(target_ptr_b, 0x8) - pos_z;
    const f32 d_sq = std::fmaf(
        static_cast<f32>(dir_to_target->z), static_cast<f32>(dir_to_target->z),
        std::fmaf(static_cast<f32>(dir_to_target->x), static_cast<f32>(dir_to_target->x),
                  static_cast<f32>(dir_to_target->y) * static_cast<f32>(dir_to_target->y)));
    if (d_sq > zero) {
        const f32 inv = invSqrtStep(d_sq, 0x10073ce0u, 0x10073cdcu);
        dir_to_target->x = static_cast<f32>(dir_to_target->x) * inv;
        dir_to_target->y = static_cast<f32>(dir_to_target->y) * inv;
        dir_to_target->z = static_cast<f32>(dir_to_target->z) * inv;
    }

    botw::abi::call<void>(0x037cfcc4u, dir_to_target.ptr(), dir_to_target.ptr(), up_dir.ptr());
    const s32 weapon_idx_b = detail::readField<s32>(detail::readPtr(self, 0x18), 0x0);
    const f32 reach_b = botw::abi::call<f32>(0x02b6bce4u, detail::readPtr(self, 0x0), weapon_idx_b);
    const f32 half_reach = reach_b * half;

    dir_to_target->x = (static_cast<f32>(dir_to_target->x) * half_reach) + pos_x;
    dir_to_target->y = (static_cast<f32>(dir_to_target->y) * half_reach) + pos_y;
    dir_to_target->z = (static_cast<f32>(dir_to_target->z) * half_reach) + pos_z;

    const f32 hdx = static_cast<f32>(dir_to_target->x) - pos_x;
    const f32 hdz = static_cast<f32>(dir_to_target->z) - pos_z;
    const f32 h_sq = std::fmaf(hdx, hdx, hdz * hdz);
    const f32 h_dist =
        (h_sq > zero) ? (invSqrtStep(h_sq, 0x10073ce0u, 0x10073cdcu) * h_sq) : (zero * h_sq);
    detail::writeField<f32>(self, 0x54, h_dist);

    const u32 zero_bits = detail::readGlobal<u32>(0x10073cd4u);
    botw::GuestLocal<be<u32>> out_speed(zero_bits);
    botw::GuestLocal<be<u32>> out_time(zero_bits);

    botw::GuestLocal<sead::Vector3f> vel_out{};
    botw::abi::call<void>(0x02b6659cu, vel_out.ptr(), detail::readPtr(self, 0x0));

    const f32 scale_dt = detail::readGlobal<f32>(0x10073cecu);
    botw::GuestLocal<sead::Vector3f> scaled_vel{};
    scaled_vel->x = static_cast<f32>(vel_out->x) * scale_dt;
    scaled_vel->y = static_cast<f32>(vel_out->y) * scale_dt;
    scaled_vel->z = static_cast<f32>(vel_out->z) * scale_dt;

    const f32 jump_height = detail::readField<f32>(detail::readPtr(self, 0x1c), 0x0);
    if (botw::abi::call<u32>(0x02b651a4u, out_speed.ptr(), out_time.ptr(), dir_to_target.ptr(),
                             detail::readPtr(self, 0x14), scaled_vel.ptr(), jump_height) != 0u) {
        const u32 speed_bits = static_cast<u32>(*out_speed);
        detail::writeField<u32>(self, 0x4c, speed_bits);
        detail::writeField<u32>(self, 0x48, speed_bits);
        botw::abi::call<void>(0x037941a4u, detail::fieldPtr(self, 0x48),
                              detail::readPtr(self, 0x10));
        finishJumpAttackEnter(self, phys, one);
        return;
    }

    botw::GuestLocal<sead::Vector3f> vel_dir{};
    vel_dir->x = scaled_vel->x;
    vel_dir->y = scaled_vel->y;
    vel_dir->z = scaled_vel->z;
    f32 v_len = std::fmaf(static_cast<f32>(vel_dir->z), static_cast<f32>(vel_dir->z),
                          std::fmaf(static_cast<f32>(vel_dir->x), static_cast<f32>(vel_dir->x),
                                    static_cast<f32>(vel_dir->y) * static_cast<f32>(vel_dir->y)));
    if (v_len > zero) {
        const f32 inv = invSqrtStep(v_len, 0x10073ce0u, 0x10073cdcu);
        vel_dir->x = static_cast<f32>(vel_dir->x) * inv;
        vel_dir->y = static_cast<f32>(vel_dir->y) * inv;
        vel_dir->z = static_cast<f32>(vel_dir->z) * inv;
        v_len *= inv;
    }

    const f32 t_sq = detail::readField<f32>(detail::readPtr(self, 0x1c), 0x0) / (v_len * half);
    const f32 flight_t =
        (t_sq > zero) ? (invSqrtStep(t_sq, 0x10073ce0u, 0x10073cdcu) * t_sq) : (zero * t_sq);

    void* target_ptr_c = detail::readPtr(self, 0x14);
    botw::GuestLocal<sead::Vector3f> delta_pos{};
    delta_pos->x = detail::readField<f32>(target_ptr_c, 0x0) - static_cast<f32>(dir_to_target->x);
    delta_pos->y = detail::readField<f32>(target_ptr_c, 0x4) - static_cast<f32>(dir_to_target->y);
    delta_pos->z = detail::readField<f32>(target_ptr_c, 0x8) - static_cast<f32>(dir_to_target->z);

    if (flight_t > zero) {
        const f32 horiz_d = botw::abi::call<f32>(0x037cfd80u, delta_pos.ptr(), vel_dir.ptr());
        const u32 spd_bits = std::bit_cast<u32>(horiz_d / flight_t);
        detail::writeField<u32>(self, 0x48, spd_bits);
        detail::writeField<u32>(self, 0x4c, spd_bits);
    } else {
        detail::writeField<u32>(self, 0x48, zero_bits);
        detail::writeField<u32>(self, 0x4c, zero_bits);
    }
    botw::abi::call<void>(0x037941a4u, detail::fieldPtr(self, 0x48), detail::readPtr(self, 0x10));
    finishJumpAttackEnter(self, phys, one);
}

void initGuestSafeString(sead::SafeString& out, u32 guest_str_addr) {
#if BOTW_GUEST_LAYOUT
    out.mStringTop = gptr<const char>::from_raw(guest_str_addr);
    out.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#else
    (void)guest_str_addr;
    out.mStringTop = "";
#endif
}

[[maybe_unused]] void ai_JumpAttack_loadParams_026dcf64(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<sead::SafeString> key;
    initGuestSafeString(*key, 0x10115840u);
    botw::GuestLocal<be<u32>> default_val(botw::abi::call<u32>(0x030eb608u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf{};
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = 0x026dd0ccu;

    void* target_field = detail::fieldPtr(self, 0x20);
    ksys::act::ai::ActionBase* action = self;
    while (true) {
        if (action->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
            const s32 count = action->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                ksys::act::ai::ActionBase* child = action->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(*pmf);
                if (botw::abi::call<bool>(0x026dd2ccu, child, target_field, key.ptr(),
                                          pmf_copy.ptr(), default_val.ptr())) {
                    return;
                }
            }
            break;
        }
        if (botw::abi::call<bool>(0x026dd0ccu, &action->mParams, target_field, key.ptr())) {
            return;
        }
        if (action->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild)) {
            break;
        }
        action = action->vcallGetCurrentChild();
        if (action == nullptr) {
            break;
        }
    }

    botw::abi::call<void>(0x030e9e50u, self, key.ptr());
    detail::writeField<u32>(self, 0x20, static_cast<u32>(*default_val));
}

} // namespace

void JumpAttack::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mIsForceGuardBreak_s, "IsForceGuardBreak");
}

bool JumpAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104897e0u, 0x104897dcu, 0x10073cc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10073c8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10073c7cu>>(type);
}

void JumpAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x026dcc24u, this, params);
}

void JumpAttack::calc_() {
    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (phys == nullptr) {
        detail::setFailed(this);
        return;
    }

    const f32 dist = botw::abi::call<f32>(0x02b6c000u, detail::ptrOf(mActor),
                                          static_cast<s32>(*detail::ptrOf(mWeaponIdx_s)));
    botw::abi::call<void>(0x0294ffa8u, detail::ptrOf(mActor), 0u,
                          static_cast<f32>(*detail::ptrOf(mJustAvoidSideDist_s)) + dist,
                          static_cast<f32>(*detail::ptrOf(mJustAvoidBackDist_s)) + dist,
                          static_cast<f32>(*detail::ptrOf(mJustAvoidAngle_s)));

    const u8 state_pre = detail::readField<u8>(this, 0x64);
    if (state_pre == 1u || state_pre == 2u) {
        const f32 rate = detail::vcallAt<f32>(this, 0xc, 0x10c);
        botw::abi::call<void>(0x037940ecu, detail::fieldPtr(this, 0x48), rate);
    } else {
        botw::abi::call<void>(0x037940ecu, detail::fieldPtr(this, 0x48),
                              detail::readGlobal<f32>(0x10073d18u));
    }
    botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x48));
    botw::abi::call<void>(0x03448b44u, phys,
                          detail::readField<f32>(this, 0x48) *
                              detail::readGlobal<f32>(0x10073cf0u));

    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<std::array<be<u32>, 3>> dir_buf{};
    (*dir_buf)[0] = detail::readField<u32>(actor, 0x200);
    (*dir_buf)[1] = detail::readField<u32>(actor, 0x210);
    (*dir_buf)[2] = detail::readField<u32>(actor, 0x220);
    botw::abi::call<void>(0x02b63230u, phys, dir_buf.ptr());
    botw::abi::call<void>(0x02b744a0u, phys, detail::readGlobal<f32>(0x10073d1cu));

    const u8 state = detail::readField<u8>(this, 0x64);
    const f32 anim_blend = detail::readGlobal<f32>(0x10073cd8u);
    if (state == 1u) {
        void* p2 = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
        if (p2 != nullptr && (detail::readField<u32>(p2, 0xe8) & 1u) != 0u) {
            actor = detail::ptrOf(mActor);
            botw::GuestLocal<sead::Vector3f> actor_pos{};
            detail::writeField<u32>(actor_pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
            detail::writeField<u32>(actor_pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
            detail::writeField<u32>(actor_pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));

            botw::GuestLocal<sead::Vector3f> vel_out{};
            botw::abi::call<void>(0x02b6659cu, vel_out.ptr(), actor);
            const f32 dt = detail::readGlobal<f32>(0x10073cecu);
            f32 vx = static_cast<f32>(vel_out->x) * dt;
            f32 vy = static_cast<f32>(vel_out->y) * dt;
            f32 vz = static_cast<f32>(vel_out->z) * dt;
            f32 len = std::fma(vz, vz, std::fma(vx, vx, vy * vy));
            const f32 zero = detail::readGlobal<f32>(0x10073cd4u);
            if (len > zero) {
                const f32 inv = invSqrtStep(len, 0x10073ce0u, 0x10073cdcu);
                vx *= inv;
                vy *= inv;
                vz *= inv;
                len *= inv;
            }

            const f32 dx = static_cast<f32>(actor_pos->x) - detail::readField<f32>(this, 0x58);
            const f32 dz = static_cast<f32>(actor_pos->z) - detail::readField<f32>(this, 0x60);
            const f32 xz_sq = std::fma(dx, dx, dz * dz);
            actor = detail::ptrOf(mActor);
            const f32 vel_x = detail::readField<f32>(actor, 0x25c);
            const f32 vel_y = detail::readField<f32>(actor, 0x260);
            const f32 vel_z = detail::readField<f32>(actor, 0x264);
            const f32 dot = std::fma(vel_z, -vz, vel_x * (-vx) + vel_y * (-vy));
            const f32 xz_dist = (xz_sq > zero)
                                    ? (invSqrtStep(xz_sq, 0x10073ce0u, 0x10073cdcu) * xz_sq)
                                    : (zero * xz_sq);

            bool do_ray = false;
            if (detail::readField<f32>(this, 0x54) < xz_dist || dot < zero) {
                do_ray = true;
            } else if (dot == zero) {
                const f32 spd = botw::abi::call<f32>(
                    0x03c6fcf0u, detail::fieldPtr(detail::ptrOf(mActor), 0x25c));
                if (spd < static_cast<f32>(*detail::ptrOf(mMaxSpeed_s))) {
                    do_ray = true;
                }
            }

            if (do_ray) {
                if (botw::abi::call<u32>(0x022bb2b8u, this) != 0u) {
                    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10073d24u), 0u, 0u,
                                          0u, anim_blend);
                    detail::writeField<u8>(this, 0x64, 3u);
                } else {
                    const f32 k = detail::readGlobal<f32>(0x10073d20u);
                    const f32 step_base = std::fabs(dot) * len;
                    const f32 step_scaled = step_base * k;
                    const f32 drop = std::fma(step_scaled, k, step_base);
                    botw::GuestLocal<sead::Vector3f> ray_end{};
                    ray_end->x = actor_pos->x;
                    ray_end->y = static_cast<f32>(actor_pos->y) - drop;
                    ray_end->z = actor_pos->z;
                    if (botw::abi::call<u32>(0x02b678a8u, actor_pos.ptr(), ray_end.ptr(), nullptr,
                                             nullptr, nullptr) != 0u) {
                        detail::writeField<u8>(this, 0x64, 2u);
                    }
                }
            }
        }
    } else if (state == 2u) {
        if (botw::abi::call<u32>(0x022bb2b8u, this) != 0u) {
            botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10073d24u), 1u, 0u, 0u,
                                  anim_blend);
            detail::writeField<u8>(this, 0x64, 3u);
        }
    } else if (state == 3u) {
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
            detail::setFinished(this);
        }
    }

    botw::GuestLocal<sead::SafeString> event_name;
    initGuestSafeString(*event_name, 0x10263a00u);
    const f32 atk_f = detail::readGlobal<f32>(0x10073ce8u);
    if (botw::abi::call<u32>(0x02953430u, detail::ptrOf(mActor), event_name.ptr(), 0u, 0u) != 0u) {
        const u32 flags = botw::abi::call<u32>(0x022bb608u, this);
        botw::abi::call<void>(0x0294d048u, detail::ptrOf(mActor),
                              static_cast<s32>(*detail::ptrOf(mWeaponIdx_s)), flags,
                              event_name.ptr(), 0u, 1u, 1u, 0u, 1u, atk_f, atk_f);
        return;
    }

    if (botw::abi::call<u32>(0x02953484u, detail::ptrOf(mActor), 0u, 0u, 0u) != 0u) {
        botw::GuestLocal<JumpAttackOffParam> off{};
        off->field00 = 1u;
        off->field04 = 0u;
        off->field08 = atk_f;
        off->field0c = atk_f;
        off->field10 = -1;
        off->flag14 = 0;
        off->field18 = 1u;
        off->field1c = 1u;
        off->field20 = 0u;
        off->field24 = 1u;
        off->flag28 = 0;
        botw::abi::call<void>(0x0294cbccu, detail::ptrOf(mActor),
                              static_cast<s32>(*detail::ptrOf(mWeaponIdx_s)), off.ptr());
    }
}

BOTW_EXPORT(0x022baab8, &action_JumpAttack_enter_022baab8);
BOTW_EXPORT(0x026dcccc, &JumpAttack::enter_);
BOTW_EXPORT(0x022bb624, &JumpAttack::calc_);
BOTW_EXPORT(0x022bbd78, &JumpAttack::loadParams_);
BOTW_EXPORT(0x022bc30c, &JumpAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026dd6ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026dcf64, &ai_JumpAttack_loadParams_026dcf64);

} // namespace uking::action
