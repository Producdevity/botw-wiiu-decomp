// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonFallAttack.h"

#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

constexpr u32 kGanonSafeStringVtable = 0x10263910u;
constexpr u32 kGanonVec3ZeroAddr = 0x10549dd0u;
constexpr u32 kGanonVec3UpAddr = 0x10549de8u;
constexpr u32 kGanonCoreIdxTableAddr = 0x1054aba0u;
constexpr u32 kGanonCoreScaleHolderAddr = 0x1047c258u;

struct GanonSafeString {
    be<u32> mStrPtr{};
    be<u32> mVtable{};
};
BOTW_CHECK_SIZE(GanonSafeString, 0x08);

struct GanonVec3f {
    be<f32> x{};
    be<f32> y{};
    be<f32> z{};
};
BOTW_CHECK_SIZE(GanonVec3f, 0x0c);

struct GanonMatrix33 {
    be<f32> m[3][3]{};
};
BOTW_CHECK_SIZE(GanonMatrix33, 0x24);

struct GanonMatrix34 {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(GanonMatrix34, 0x30);

struct GanonEffectLink {
    u8 mByte0{};
    BOTW_PAD(0x01, 0x03);
    be<u32> mWord4{};
    u8 mByte8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(GanonEffectLink, 0x0c);

f32 ganonInvSqrt(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_sq = static_cast<f32>(estimate * estimate);
    const f32 est_half = static_cast<f32>(estimate * static_cast<f64>(half));
    return -std::fmaf(est_sq, x, -three) * est_half;
}

void ganonCopyRawVec3(void* dst, const void* src) {
    detail::writeField<u32>(dst, 0x00, detail::readField<u32>(src, 0x00));
    detail::writeField<u32>(dst, 0x04, detail::readField<u32>(src, 0x04));
    detail::writeField<u32>(dst, 0x08, detail::readField<u32>(src, 0x08));
}

void ganonNormalizeVec3At(void* vec, f32 zero, f32 half, f32 three) {
    const f32 vx = detail::readField<f32>(vec, 0x00);
    const f32 vy = detail::readField<f32>(vec, 0x04);
    const f32 vz = detail::readField<f32>(vec, 0x08);
    const f32 len_sq = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
    if (len_sq > zero) {
        const f32 inv = ganonInvSqrt(len_sq, half, three);
        detail::writeField<f32>(vec, 0x00, vx * inv);
        detail::writeField<f32>(vec, 0x04, vy * inv);
        detail::writeField<f32>(vec, 0x08, vz * inv);
    }
}

f32 ganonReadCoreScale() {
    const u32 core_id = botw::abi::call<u32>(0x020077c4u);
    const u32 raw_idx = detail::readGlobal<u32>(kGanonCoreIdxTableAddr + core_id * 4u);
    void* holder = detail::readGlobalPtr(kGanonCoreScaleHolderAddr);
    const u32 slot = (raw_idx < 3u) ? raw_idx : 0u;
    const void* scale_ptr = detail::readPtr(holder, 0xc0 + static_cast<s32>(slot * 4u));
    return detail::readField<f32>(scale_ptr, 0x00);
}

void ganonWriteVec3Bits(GanonVec3f* dst, u32 x_bits, u32 y_bits, u32 z_bits) {
    std::memcpy(&dst->x, &x_bits, sizeof(x_bits));
    std::memcpy(&dst->y, &y_bits, sizeof(y_bits));
    std::memcpy(&dst->z, &z_bits, sizeof(z_bits));
}

bool ganonCheckType(void* obj, u32 flag_addr, u32 type_slot_addr, u32 type_init_addr) {
    if (detail::readGlobal<u32>(flag_addr) == 0u) {
        detail::writeGlobal<u32>(flag_addr, 1u);
        detail::writeGlobal<u32>(type_slot_addr, type_init_addr);
    }
    return obj != nullptr &&
           detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(type_slot_addr)) != 0u;
}

} // namespace

bool GanonFallAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488fa4u, 0x10488fa0u, 0x1005fdb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005fda8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005fd98u>>(type);
}

bool GanonFallAttack::init_(sead::Heap* heap) { return true; }

void GanonFallAttack::loadParams_() {
    getStaticParam(&mIsEmitShockWave_s, "IsEmitShockWave");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void GanonFallAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        detail::setFailed(this);
        return;
    }
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x34), detail::ptrOf(mActor));
    detail::writeField<u8>(this, 0x19, static_cast<u8>(0u));
    detail::writeField<f32>(this, 0x28, 0.0f);
    detail::writeField<u8>(this, 0x18, static_cast<u8>(1u));
    detail::writeField<f32>(this, 0x2c, 0.0f);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x1005fe20u), 0u, 0u, 0u, -1.0f);
    auto* gval_2 = detail::readGlobalPtr(0x10488f34u);
    if (gval_2 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_3 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4, static_cast<u32>((val_4 | 8u)));
        return;
    } else {
        detail::writeGlobal<u32>(0x10488f34u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10488f38u, static_cast<u32>(0x1005fe08u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_5 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_5 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4, static_cast<u32>((val_6 | 8u)));
        return;
    }
}

void GanonFallAttack::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        auto* gval_2 = detail::readGlobalPtr(0x10488f34u);
        if (gval_2 != nullptr) {
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10488f38u));
            if (res_3 == 0) {
                return;
            }
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
            detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                    static_cast<u32>((val_4 & 0xfffffff7u)));
            return;
        } else {
            detail::writeGlobal<u32>(0x10488f34u, static_cast<u32>(1u));
            detail::writeGlobal<u32>(0x10488f38u, static_cast<u32>(0x1005fe08u));
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 res_5 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10488f38u));
            if (res_5 == 0) {
                return;
            }
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
            detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                    static_cast<u32>((val_6 & 0xfffffff7u)));
            return;
        }
    } else {
        botw::abi::call<void>(0x0344ae90u, res_1, detail::globalPtr(0x10549dd0u));
        botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
        auto* gval_7 = detail::readGlobalPtr(0x10488f34u);
        if (gval_7 != nullptr) {
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 res_8 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10488f38u));
            if (res_8 == 0) {
                return;
            }
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 val_9 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
            detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                    static_cast<u32>((val_9 & 0xfffffff7u)));
            return;
        } else {
            detail::writeGlobal<u32>(0x10488f34u, static_cast<u32>(1u));
            detail::writeGlobal<u32>(0x10488f38u, static_cast<u32>(0x1005fe08u));
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 res_10 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                              detail::globalPtr(0x10488f38u));
            if (res_10 == 0) {
                return;
            }
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 val_11 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
            detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                    static_cast<u32>((val_11 & 0xfffffff7u)));
            return;
        }
    }
}

void GanonFallAttack::calc_() {
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr) {
        detail::setFailed(this);
        return;
    }

    const u32 zero_bits = detail::readGlobal<u32>(0x1005fe18u);
    const f32 zero = detail::bitsToFloat(zero_bits);
    const f32 half = detail::readGlobal<f32>(0x1005fe2cu);
    const f32 three = detail::readGlobal<f32>(0x1005fe30u);
    const f32 step_rate = detail::readGlobal<f32>(0x1005fe34u);

    if (detail::readField<u8>(this, 0x18) != 0u) {
        if (botw::abi::call<u32>(0x02953354u, detail::ptrOf(mActor), 0x2fu, 0u, 0u, 0u) == 0u)
            return;

        botw::GuestLocal<GanonMatrix34> rot_mtx{};
        detail::copyWords(rot_mtx.ptr(), detail::fieldPtr(detail::ptrOf(mActor), 0x1f8), 12u);
        botw::abi::call<void>(0x03c700b0u, rot_mtx.ptr(), rot_mtx.ptr(), zero, step_rate, zero);

        void* dir_ptr = detail::fieldPtr(this, 0x1c);
        ganonCopyRawVec3(dir_ptr, detail::fieldPtr(body, 0x40));
        ganonNormalizeVec3At(dir_ptr, zero, half, three);

        const void* up_vec = detail::globalPtr(kGanonVec3UpAddr);
        const f32 up_scale = detail::readGlobal<f32>(0x1005fe38u);
        botw::GuestLocal<GanonVec3f> scaled_up{};
        scaled_up->x = detail::readField<f32>(up_vec, 0x00) * up_scale;
        scaled_up->y = detail::readField<f32>(up_vec, 0x04) * up_scale;
        scaled_up->z = detail::readField<f32>(up_vec, 0x08) * up_scale;
        botw::abi::call<void>(0x0344a2fcu, body, scaled_up.ptr());

        const void* target = detail::ptrOf(mTargetPos_d);
        botw::GuestLocal<GanonVec3f> to_target{};
        to_target->x =
            detail::readField<f32>(target, 0x00) - detail::readField<f32>(rot_mtx.ptr(), 0x0c);
        to_target->y = zero;
        to_target->z =
            detail::readField<f32>(target, 0x08) - detail::readField<f32>(rot_mtx.ptr(), 0x2c);

        const f32 tx = static_cast<f32>(to_target->x);
        const f32 tz = static_cast<f32>(to_target->z);
        const f32 xz_sq = std::fmaf(tx, tx, tz * tz);
        if (xz_sq > zero) {
            const f32 inv = ganonInvSqrt(xz_sq, half, three);
            to_target->x = tx * inv;
            to_target->y = zero * inv;
            to_target->z = tz * inv;
        }

        const f32 speed_scale = detail::readGlobal<f32>(0x1005fe3cu) * ganonReadCoreScale();
        to_target->x = static_cast<f32>(to_target->x) * speed_scale;
        to_target->y = static_cast<f32>(to_target->y) * speed_scale;
        to_target->z = static_cast<f32>(to_target->z) * speed_scale;
        botw::abi::call<void>(0x0344ae90u, body, to_target.ptr());

        detail::writeField<u8>(this, 0x18, 0u);
        void* effect_obj = botw::abi::call<void*>(0x02b757a8u, detail::ptrOf(mActor));
        if (effect_obj != nullptr) {
            botw::abi::call<void>(0x0318ac7cu, effect_obj);
            botw::abi::call<void>(0x0318ddb0u, effect_obj);
            botw::abi::call<void>(0x0318e970u, effect_obj);
            botw::abi::call<void>(0x0318ee40u, effect_obj);
        }
        return;
    }

    void* actor = detail::ptrOf(mActor);
    const u32 ax_bits = detail::readField<u32>(actor, 0x204);
    const u32 ay_bits = detail::readField<u32>(actor, 0x214);
    const u32 az_bits = detail::readField<u32>(actor, 0x224);
    botw::GuestLocal<GanonVec3f> actor_pos{};
    ganonWriteVec3Bits(actor_pos.ptr(), ax_bits, ay_bits, az_bits);

    const void* target = detail::ptrOf(mTargetPos_d);
    botw::GuestLocal<GanonVec3f> steer_dir{};
    steer_dir->x = detail::readField<f32>(target, 0x00) - detail::bitsToFloat(ax_bits);
    steer_dir->y = detail::readField<f32>(target, 0x04) - detail::bitsToFloat(ay_bits);
    steer_dir->z = detail::readField<f32>(target, 0x08) - detail::bitsToFloat(az_bits);

    const f32 grav_step = step_rate * ganonReadCoreScale();
    void* dir_ptr = detail::fieldPtr(this, 0x1c);
    botw::abi::call<void>(0x020077e4u, dir_ptr, detail::globalPtr(kGanonVec3UpAddr), grav_step);
    ganonNormalizeVec3At(dir_ptr, zero, half, three);
    botw::abi::call<void>(0x037cfcc4u, steer_dir.ptr(), steer_dir.ptr(), dir_ptr);
    ganonNormalizeVec3At(steer_dir.ptr(), zero, half, three);

    botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x34), detail::ptrOf(mActor));
    botw::GuestLocal<be<f32>> target_speed(detail::readGlobal<f32>(0x1005fe40u));
    botw::abi::call<void>(0x037941f0u, detail::fieldPtr(this, 0x28), target_speed.ptr(), step_rate);
    const f32 cur_speed = detail::readField<f32>(this, 0x28);

    if (botw::abi::call<u32>(0x029534d8u, detail::ptrOf(mActor), 0x29u, 0u, 0u, 0u) == 0u) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(steer_dir.ptr(), 0x00, detail::readField<u32>(actor, 0x200));
        detail::writeField<u32>(steer_dir.ptr(), 0x04, detail::readField<u32>(actor, 0x210));
        detail::writeField<u32>(steer_dir.ptr(), 0x08, detail::readField<u32>(actor, 0x220));
        ganonNormalizeVec3At(steer_dir.ptr(), zero, half, three);
        botw::abi::call<void>(0x037cfcc4u, steer_dir.ptr(), steer_dir.ptr(), dir_ptr);
        ganonNormalizeVec3At(steer_dir.ptr(), zero, half, three);
    }

    const f32 damp_rate = detail::readGlobal<f32>(0x1005fe44u);
    botw::abi::call<void>(0x02b7fe28u, detail::fieldPtr(this, 0x34), steer_dir.ptr(), dir_ptr, 1u,
                          cur_speed, cur_speed * half, cur_speed * damp_rate);
    botw::abi::call<void>(0x0344a2d0u, body, dir_ptr);
    botw::abi::call<void>(0x02b81480u, detail::fieldPtr(this, 0x34), body);

    botw::GuestLocal<GanonVec3f> probe_out{};
    botw::abi::call<void>(0x0379864cu, detail::ptrOf(mActor), probe_out.ptr());

    botw::GuestLocal<GanonVec3f> ray_end{};
    ganonWriteVec3Bits(ray_end.ptr(), ax_bits, 0u, az_bits);
    ray_end->y = detail::bitsToFloat(ay_bits) - detail::readGlobal<f32>(0x1005fe48u);

    if (detail::readField<u8>(this, 0x19) != 0u) {
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u)
            detail::setFinished(this);
        return;
    }

    botw::GuestLocal<GanonVec3f> ray_hit{};
    if (botw::abi::call<u32>(0x02b678a8u, actor_pos.ptr(), ray_end.ptr(), ray_hit.ptr(), 0u, 0u,
                             zero) == 0u) {
        if (detail::readField<u8>(this, 0x19) != 0u &&
            botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
            detail::setFinished(this);
        }
        return;
    }

    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x1005fe5cu), 0u, 0u, 0u,
                          detail::readGlobal<f32>(0x1005fe1cu));
    detail::writeField<u8>(this, 0x19, 1u);
    botw::abi::call<void>(0x0344ae90u, body, detail::globalPtr(kGanonVec3ZeroAddr));

    u8 emit_shock = detail::readField<u8>(detail::ptrOf(mIsEmitShockWave_s), 0x00);
    actor = detail::ptrOf(mActor);
    if (ganonCheckType(actor, 0x10488f34u, 0x10488f38u, 0x1005fe08u)) {
        u32 flags_ea4 = detail::readField<u32>(actor, 0xea4);
        if ((flags_ea4 & 0x00040000u) != 0u) {
            const u16 flags_ec8 = detail::readField<u16>(actor, 0xec8);
            detail::writeField<u16>(actor, 0xec8, static_cast<u16>(flags_ec8 | 0x0100u));
            emit_shock = 0u;
            detail::writeField<u32>(actor, 0xea4, flags_ea4 & ~0x00040000u);
        }
        detail::writeField<u32>(actor, 0xea0, 0u);
        flags_ea4 = detail::readField<u32>(actor, 0xea4);
        detail::writeField<u32>(actor, 0xea4, flags_ea4 & ~0x00000008u);
    }

    if (emit_shock == 0u)
        return;

    actor = detail::ptrOf(mActor);
    void* shock_owner =
        ganonCheckType(actor, 0x104867bcu, 0x104867b8u, 0x1005fdf8u) ? actor : nullptr;
    bool has_shock_actor = false;
    if (shock_owner != nullptr) {
        botw::GuestLocal<GanonSafeString> key{};
        key->mStrPtr = 0x1005fe50u;
        key->mVtable = kGanonSafeStringVtable;
        void* lookup =
            botw::abi::call<void*>(0x031271f0u, detail::fieldPtr(shock_owner, 0xbf0), key.ptr());
        if (botw::abi::call<u32>(0x0378da88u, lookup) != 0u)
            has_shock_actor = true;
    }
    if (!has_shock_actor)
        return;

    actor = detail::ptrOf(mActor);
    botw::GuestLocal<GanonMatrix33> basis{};
    detail::copyWords(detail::fieldPtr(basis.ptr(), 0x00), detail::fieldPtr(actor, 0x1f8), 3u);
    detail::copyWords(detail::fieldPtr(basis.ptr(), 0x0c), detail::fieldPtr(actor, 0x208), 3u);
    detail::copyWords(detail::fieldPtr(basis.ptr(), 0x18), detail::fieldPtr(actor, 0x218), 3u);

    botw::GuestLocal<GanonVec3f> fwd{};
    detail::writeField<u32>(fwd.ptr(), 0x00, detail::readField<u32>(actor, 0x200));
    detail::writeField<u32>(fwd.ptr(), 0x04, detail::readField<u32>(actor, 0x210));
    detail::writeField<u32>(fwd.ptr(), 0x08, detail::readField<u32>(actor, 0x220));
    ganonNormalizeVec3At(fwd.ptr(), zero, half, three);

    botw::abi::call<void>(0x037cffacu, basis.ptr(), fwd.ptr(), detail::globalPtr(kGanonVec3UpAddr),
                          0u);

    const f32 dy = static_cast<f32>(ray_hit->y) - detail::bitsToFloat(ay_bits);
    const f32 m00 = detail::readField<f32>(basis.ptr(), 0x00);
    const f32 m01 = detail::readField<f32>(basis.ptr(), 0x04);
    const f32 m02 = detail::readField<f32>(basis.ptr(), 0x08);
    const f32 m10 = detail::readField<f32>(basis.ptr(), 0x0c);
    const f32 m11 = detail::readField<f32>(basis.ptr(), 0x10);
    const f32 m12 = detail::readField<f32>(basis.ptr(), 0x14);
    const f32 m20 = detail::readField<f32>(basis.ptr(), 0x18);
    const f32 m21 = detail::readField<f32>(basis.ptr(), 0x1c);
    const f32 m22 = detail::readField<f32>(basis.ptr(), 0x20);

    const f32 off_x = std::fmaf(m02, zero, std::fmaf(m00, zero, m01 * dy));
    const f32 off_y = std::fmaf(m12, zero, std::fmaf(m10, zero, m11 * dy));
    const f32 off_z = std::fmaf(m22, zero, std::fmaf(m20, zero, m21 * dy));

    const f32 spawn_x = off_x + detail::bitsToFloat(ax_bits);
    const f32 spawn_y = off_y + detail::bitsToFloat(ay_bits);
    const f32 spawn_z = off_z + detail::bitsToFloat(az_bits);

    botw::GuestLocal<GanonMatrix34> spawn_mtx{};
    ganonCopyRawVec3(detail::fieldPtr(spawn_mtx.ptr(), 0x00), detail::fieldPtr(basis.ptr(), 0x00));
    detail::writeField<f32>(spawn_mtx.ptr(), 0x0c, spawn_x);
    ganonCopyRawVec3(detail::fieldPtr(spawn_mtx.ptr(), 0x10), detail::fieldPtr(basis.ptr(), 0x0c));
    detail::writeField<f32>(spawn_mtx.ptr(), 0x1c, spawn_y);
    ganonCopyRawVec3(detail::fieldPtr(spawn_mtx.ptr(), 0x20), detail::fieldPtr(basis.ptr(), 0x18));
    detail::writeField<f32>(spawn_mtx.ptr(), 0x2c, spawn_z);

    botw::GuestLocal<GanonEffectLink> effect_link{};
    effect_link->mByte0 = 0u;
    effect_link->mWord4 = 0u;
    effect_link->mByte8 = 0u;

    const u32 scale_bits = detail::readGlobal<u32>(0x1005fe4cu);
    botw::GuestLocal<GanonVec3f> scale_vec{};
    ganonWriteVec3Bits(scale_vec.ptr(), scale_bits, scale_bits, scale_bits);

    botw::GuestLocal<GanonSafeString> key{};
    key->mStrPtr = 0x1005fe50u;
    key->mVtable = kGanonSafeStringVtable;
    const void* entry =
        botw::abi::call<const void*>(0x031271f0u, detail::fieldPtr(shock_owner, 0xbf0), key.ptr());

    const s32 entry_idx = detail::readField<s32>(entry, 0x04);
    if (entry_idx == -1) {
        botw::abi::call<void>(0x031f9dc0u, effect_link.ptr(), 0u);
    } else {
        void* handle_a = botw::abi::call<void*>(0x0378d87cu, detail::readPtr(entry, 0x00));
        const u8 entry_flag = detail::readField<u8>(entry, 0x08);
        void* obj_b = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(entry, 0x00),
                                             static_cast<u32>(entry_idx), entry_flag);
        if (obj_b != nullptr) {
            void* cast_b =
                ganonCheckType(obj_b, 0x10485cd8u, 0x10485cdcu, 0x1005fdc8u) ? obj_b : nullptr;
            botw::abi::call<void>(0x031f9dc0u, effect_link.ptr(), cast_b);
        }
        if (handle_a != nullptr)
            botw::abi::call<void>(0x030bb69cu, handle_a);
    }

    if (botw::abi::call<u32>(0x030e0f04u, effect_link.ptr()) != 0u) {
        botw::abi::call<void>(0x030e0e24u, effect_link.ptr(), spawn_mtx.ptr(), 0u, 0u,
                              scale_vec.ptr(), 0u, 0u, static_cast<u32>(-1));
    }
    botw::abi::call<void>(0x031f9d70u, effect_link.ptr(), 2u);
}

BOTW_EXPORT(0x02242fa0, &GanonFallAttack::calc_);
BOTW_EXPORT(0x02242e98, &GanonFallAttack::enter_);
BOTW_EXPORT(0x02243ab4, &GanonFallAttack::leave_);
BOTW_EXPORT(0x0224421c, &GanonFallAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02242e90, &GanonFallAttack::init_);
BOTW_EXPORT(0x02243b84, &GanonFallAttack::loadParams_);

} // namespace uking::action
