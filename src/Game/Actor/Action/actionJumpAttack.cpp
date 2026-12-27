// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionJumpAttack.h"

#include <array>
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
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(est * est);
    const f32 half_est = static_cast<f32>(est) * detail::readGlobal<f32>(half_addr);
    return -std::fmaf(est_sq, x, -detail::readGlobal<f32>(three_addr)) * half_est;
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

BOTW_EXPORT(0x026dcccc, &JumpAttack::enter_);
BOTW_EXPORT(0x022bb624, &JumpAttack::calc_);
BOTW_EXPORT(0x022bbd78, &JumpAttack::loadParams_);
BOTW_EXPORT(0x022bc30c, &JumpAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026dd6ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026dcf64, &ai_JumpAttack_loadParams_026dcf64);

} // namespace uking::action
